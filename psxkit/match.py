"""F4 decompilation: does a C function rebuild to the very words of the original?

target_words(work, name): the original words of a function, read from the split's assembly
(`/* off vram WORD */` lines between its `glabel` and the next label of the same kind).
build(c_file, ...): PSY-Q-like build (GCC 2.7.2/2.8.1 for PS1 + maspsx + GNU as 2.6, from decomp.wtf's
toolchains) -> the function's words and its relocations. compare(): words equal after masking only the
bits a relocation fills (call targets, %hi/%lo of globals), which the linker decides, not the C.
"""
import os
import re
import struct
import subprocess
import tempfile

TC = os.environ.get("PSXKIT_TOOLCHAINS") or os.path.expanduser("~/.local/share/decompnet/toolchains")
LINE = re.compile(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ([0-9A-F]{8}) \*/")
R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16 = 4, 5, 6, 7


def body_words(lines):
    """(vram of the first word, words) of one function's assembly lines, up to the next glabel/endlabel.
    A data label right after `jr $ra` + its delay slot, followed only by pointers, is data parked in .text
    (SSS 0x8001484C = &func_800147E4, read by hand-written asm): not the C's job.
    Code after such a label (SSS D_80049A68, a function reached by pointer) stays."""
    words, vram = [], None
    for k, line in enumerate(lines):
        if line.lstrip().startswith(("glabel ", "endlabel ")):
            break
        if line.lstrip().startswith("alabel D_") and len(words) >= 2 and words[-2] == 0x03E00008:
            rest = [int.from_bytes(bytes.fromhex(m.group(2)), "little") for m in map(LINE.search, lines[k + 1:]) if m]
            if rest and all(0x80000000 <= w < 0x80200000 for w in rest):
                break
        m = LINE.search(line)
        if m:
            vram = vram or int(m.group(1), 16)
            words.append(int.from_bytes(bytes.fromhex(m.group(2)), "little"))  # the comment shows file bytes
    return vram, words


def target_words(work, name):
    for root, _, files in os.walk(os.path.join(work, "asm")):
        for fn in sorted(files):
            if not fn.endswith(".s"):
                continue
            with open(os.path.join(root, fn)) as f:
                text = f.read()
            i = text.find(f"glabel {name}\n")
            if i < 0:
                continue
            end = text.find(f"endlabel {name}", i)
            body = text[i:end if end > 0 else len(text)]
            vram, words = body_words(body.split("\n")[1:])
            return vram, words, body
    raise KeyError(f"{name} not in {work}/asm")


def _elf(path):
    data = open(path, "rb").read()
    shoff, = struct.unpack_from("<I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 0x2E)
    secs = [struct.unpack_from("<IIIIIIIIII", data, shoff + i * shentsize) for i in range(shnum)]
    names = secs[shstrndx]
    nm = lambda off, tab: data[tab[4] + off:data.index(b"\0", tab[4] + off)].decode()
    out = {nm(s[0], names): (i, s) for i, s in enumerate(secs)}
    return data, secs, out, nm


_LOAD = re.compile(r"\t(?:lw|lh|lhu|lb|lbu)\t(\$\w+),")
_MULT = re.compile(r"\tmult(u?)\t\$(\d+),\$(\d+)\s*$")


def sony_as(text):
    """gcc's assembly text, changed so that GNU as 2.6 writes what Sony's library assembler wrote (CMR2's
    Sony-library code built without maspsx). as 2.6 adds two nops the original does not have:
    1. after a load, when a `.set noreorder` block (a branch with its slot already filled) comes next: the load goes
       inside the block, unless the branch itself reads the loaded register (then the nop is real). The loads right
       above it go in too (the nop comes back after the one left outside), up to a `#nop` of gcc (a real wait);
    2. before `mult`/`multu` that follow a `mflo`/`mfhi` closely: the instruction is written as its word."""
    lines, out = text.split("\n"), []
    for i, line in enumerate(lines):
        m = _MULT.match(line)
        if m:
            out.append("\t.word\t0x%08x" % (int(m.group(2)) << 21 | int(m.group(3)) << 16 | (0x19 if m.group(1) else 0x18)))
            continue
        out.append(line)
        if line.strip() != ".set\tnoreorder":
            continue
        j = len(out) - 2
        while j >= 0 and (not out[j].strip() or out[j].lstrip().startswith("#")):
            j -= 1
        load = _LOAD.match(out[j]) if j >= 0 else None
        branch = next((x for x in lines[i + 1:] if x.strip() and not x.lstrip().startswith((".", "#"))), "")
        if not load or re.search(re.escape(load.group(1)) + r"(?!\w)", branch):
            continue
        first = j
        while first > 0 and _LOAD.match(out[first - 1]):
            first -= 1
        run = [x for x in out[first:j + 1]]
        del out[first:j + 1]
        out.extend(run)
    return "\n".join(out)


def build(c_file, compiler="gcc-2.7.2-psx", flags=("-O2", "-G8"), aspsx=None, include=(), maspsx=True, maspsx_args=(),
          assembler="as"):
    tc = os.path.join(TC, compiler)
    with tempfile.TemporaryDirectory() as t:
        s, ms, o = (os.path.join(t, x) for x in ("a.s", "m.s", "a.o"))
        inc = [f"-I{d}" for d in include]
        if not maspsx:  # decomp.wtf's PS1 recipe: GCC drives its own assembler
            src = c_file
            if assembler == "sonyas":  # same road, with sony_as() between the compiler and the assembler
                r = subprocess.run([f"{tc}/gcc", f"-B{tc}/", "-S", *flags, "-fno-builtin", *inc, "-o", s, c_file],
                                   capture_output=True, text=True)
                if r.returncode:
                    raise RuntimeError("compile: " + r.stderr[-2000:])
                open(ms, "w").write(sony_as(open(s).read()))
                src, flags = ms, (*flags, "-mno-mips-tfile")  # -mmips-as would run mips-tfile on a .s: there is none
            r = subprocess.run([f"{tc}/gcc", f"-B{tc}/", "-c", "-Wa,-EL", *flags, "-fno-builtin", *inc, "-o", o, src],
                               capture_output=True, text=True)
            if r.returncode:
                raise RuntimeError("compile: " + r.stderr[-2000:])
            return _function_words(o, None), ""
        r = subprocess.run([f"{tc}/gcc", f"-B{tc}/", "-S", *flags, "-fno-builtin", *inc, "-o", s, c_file],
                           capture_output=True, text=True)
        if r.returncode:
            raise RuntimeError("compile: " + r.stderr[-2000:])
        mp = os.path.join(TC, "maspsx")
        py = os.path.join(mp, "venv", "bin", "python")
        g = next((f[2:] for f in flags if f.startswith("-G")), "0")
        args = [py if os.path.exists(py) else "python3", f"{mp}/maspsx.py", "--expand-div", f"-G{g}"]
        if aspsx:
            args.append(f"--aspsx-version={aspsx}")
        args += list(maspsx_args)
        r = subprocess.run(args, input=open(s).read(), capture_output=True, text=True, timeout=60)  # reads stdin
        if r.returncode:
            raise RuntimeError("maspsx: " + r.stderr[-2000:])
        # maspsx writes `break 0x0,0x7`, which as 2.6 refuses: the word itself (code in bits 6-15, like ASPSX)
        out = re.sub(r"\bbreak\s+0x0\s*,\s*(0x[0-9A-Fa-f]+|\d+)",
                     lambda m: f".word 0x{(int(m.group(1), 0) << 6) | 0xD:X}", r.stdout)
        open(ms, "w").write(out)
        if assembler == "llvm":  # as 2.6 puts a nop before some mult/div even under noreorder; Sony's did not (SSS 23/11)
            cmd = ["llvm-mc", "-triple=mipsel", "-mcpu=mips1", "-filetype=obj", "-o", o, ms]
        else:
            cmd = [f"{tc}/as", "-EL", "-mips1", f"-G{g}", "-o", o, ms]
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode:
            raise RuntimeError("as: " + r.stderr[-2000:])
        return _function_words(o, os.path.splitext(os.path.basename(c_file))[0]), open(ms).read()


def _function_words(o, name):
    data, secs, by, nm = _elf(o)
    ti, text = by[".text"]
    symtab = by[".symtab"][1]
    strtab = secs[symtab[6]]
    funcs = []
    for k in range(symtab[5] // 16):
        st_name, value, size, info, other, shndx = struct.unpack_from("<IIIBBH", data, symtab[4] + k * 16)
        name_ = nm(st_name, strtab) if st_name else ""
        # GCC 2.x + as 2.6 mark functions OBJECT/NOTYPE: any named symbol in .text that is not a local label
        if shndx == ti and info & 0xF in (0, 1, 2) and name_ and not re.match(r"\$|\.L|L\d|__gnu_compiled", name_) \
                and "gcc2_compiled" not in name_:
            funcs.append((name_, value, size))
    relocs = {}
    for sname, (_, s) in by.items():
        if sname == ".rel.text":
            for k in range(s[5] // 8):
                off, inf = struct.unpack_from("<II", data, s[4] + k * 8)
                relocs[off] = inf & 0xFF
    raw = data[text[4]:text[4] + text[5]]
    out = {}
    funcs.sort(key=lambda f: f[1])  # address order: glued() walks to the next function
    for fname, value, size in funcs:
        if not size:  # GCC 2.x leaves size 0: up to the next function or the section end
            nxt = sorted(v for _, v, _ in funcs if v > value)
            size = (nxt[0] if nxt else len(raw)) - value
        words = list(struct.unpack_from(f"<{size // 4}I", raw, value))
        out[fname] = (words, {o - value: t for o, t in relocs.items() if value <= o < value + size})
    return out


def glued(funcs, name, n):
    """The words of `name` and, while they are fewer than n, of the functions built right after it: the split
    sometimes leaves an unlabelled function inside the previous one (SSS 8001C87C, 8003863C), so its target holds two
    functions and the C has to give both, in order. Returns (words, relocs) like funcs[name]."""
    names = list(funcs)
    i = names.index(name)
    words, relocs = list(funcs[name][0]), dict(funcs[name][1])
    while len(words) < n and i + 1 < len(names):
        i += 1
        w, r = funcs[names[i]]
        relocs.update({len(words) * 4 + k: t for k, t in r.items()})
        words += w
    return words, relocs


MASK = {R_MIPS_26: 0x03FFFFFF, R_MIPS_HI16: 0xFFFF, R_MIPS_LO16: 0xFFFF, R_MIPS_GPREL16: 0xFFFF}


def compare(target, built, relocs):
    """(equal words, total, exact): words compared with relocation bits masked on both sides.
    Trailing nops after the function (alignment) are ignored on the built side."""
    while len(built) > len(target) and built[-1] == 0:
        built = built[:-1]
    n = max(len(target), len(built))
    eq = 0
    for i in range(min(len(target), len(built))):
        m = ~MASK.get(relocs.get(i * 4), 0) & 0xFFFFFFFF
        eq += (target[i] & m) == (built[i] & m)
    return eq, n, eq == n and len(target) == len(built)


def regs_only(target, built, relocs):
    """True if the build has the target's length and every differing word (relocation bits masked) differs only in
    register fields (SPECIAL ops: rs/rt/rd; the others: rs/rt): a register-allocation near miss, a permuter's job."""
    while len(built) > len(target) and built[-1] == 0:
        built = built[:-1]
    if len(built) != len(target):
        return False
    for i, (t, b) in enumerate(zip(target, built)):
        m = ~MASK.get(relocs.get(i * 4), 0) & 0xFFFFFFFF
        if (t & m) == (b & m):
            continue
        r = 0x03FFF800 if t >> 26 == 0 else 0x03FF0000
        if t >> 26 != b >> 26 or (t & m & ~r) != (b & m & ~r):
            return False
    return True


def _mc(words):
    """llvm-mc once over all these words (one line of bytes per word) -> (returncode, instruction lines)."""
    b = "\n".join(" ".join(f"0x{x:02x}" for x in struct.pack("<I", w)) for w in words)
    r = subprocess.run(["llvm-mc", "--disassemble", "-triple=mipsel", "-mcpu=mips1"], input=b,
                       capture_output=True, text=True)
    return r.returncode, [l.strip().replace("\t", " ") for l in r.stdout.split("\n")
                          if l.strip() and not l.strip().startswith(".text")]


def disasm(words):
    """One line per word (llvm-mc, MIPS I); a word it cannot read shows as .word.
    ONE llvm-mc call for the whole list — one process per word cost 2-4 min on 700-900 word pieces;
    when the lines do not pair 1:1 with the words (a word llvm-mc cannot read), split in two down to the lone word,
    which answers exactly as the old one-word call did."""
    if not words:
        return []
    rc, lines = _mc(words)
    if rc == 0 and len(lines) == len(words):
        return lines
    if len(words) == 1:
        return [lines[-1] if lines and rc == 0 else f".word 0x{words[0]:08X}"]
    mid = len(words) // 2
    return disasm(words[:mid]) + disasm(words[mid:])


def _key(w, mask=0):
    """What alignment compares: the word without the bits a relocation may fill (the built side knows them; on
    the original side a j/jal target and a lui/addiu/load/store immediate are masked when the build has one there)."""
    return w & ~mask & 0xFFFFFFFF


def _keys(target, built, relocs):
    """(original keys, build keys): the words as align() compares them (relocation bits masked, see _key)."""
    bk = [_key(w, MASK.get(relocs.get(j * 4), 0)) for j, w in enumerate(built)]
    imm = {k for j, k in enumerate(bk) if relocs.get(j * 4) in (R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16)}
    jal = {k for j, k in enumerate(bk) if relocs.get(j * 4) == R_MIPS_26}
    tk = []
    for w in target:
        if (w & 0xFC000000) in jal:
            tk.append(w & 0xFC000000)
        elif (w & 0xFFFF0000) in imm:
            tk.append(w & 0xFFFF0000)
        else:
            tk.append(w)
    return tk, bk


def near_kind(target, built, relocs):
    """What is left between a near miss and the original, for an agent who must know when to stop (the
    helpers spent most tokens on register and order swaps a free tool closes): "regs" = only register numbers differ
    (regs_only), "order" = the same instructions, registers aside, in another order; None = something else differs."""
    while len(built) > len(target) and built[-1] == 0:
        built = built[:-1]
    if len(built) != len(target) or compare(target, built, relocs)[2]:
        return None
    if regs_only(target, built, relocs):
        return "regs"
    strip = lambda w: w & ~(0x03FFF800 if w >> 26 == 0 else 0x03FF0000) & 0xFFFFFFFF
    tk, bk = _keys(target, built, relocs)
    return "order" if sorted(map(strip, tk)) == sorted(map(strip, bk)) else None


def align(target, built, relocs):
    """Rows (i, j) pairing the original's word i with the build's word j (None = no partner), by the longest common
    run of words (difflib), so one extra or missing instruction near the top shifts nothing after it.
    Returns (rows, equal words). The score «N/M words equal» counts equal pairs along this alignment, not by position
    (29/11: func_800221DC scored 1/77 by position with the right build, one instruction too many at the start)."""
    import difflib
    while len(built) > len(target) and built[-1] == 0:
        built = built[:-1]
    tk, bk = _keys(target, built, relocs)
    sm = difflib.SequenceMatcher(None, tk, bk, autojunk=False)
    rows, eq = [], 0
    for op, i1, i2, j1, j2 in sm.get_opcodes():
        if op == "equal":
            rows += list(zip(range(i1, i2), range(j1, j2)))
            eq += i2 - i1
            continue
        a, b = list(range(i1, i2)), list(range(j1, j2))
        for k in range(max(len(a), len(b))):  # a replaced stretch stays side by side: a register swap reads as one row
            rows.append((a[k] if k < len(a) else None, b[k] if k < len(b) else None))
    return rows, eq


def report(work, c_file, name=None, compiler="gcc-2.7.2-psx", flags=("-O2", "-G8"), maspsx=False, maspsx_args=(), include=(),
           assembler="as"):
    """Text for a person or an agent: score (aligned, see align()), then target and build side by side, `*` = differs."""
    name = name or os.path.splitext(os.path.basename(c_file))[0]
    _, target, _ = target_words(work, name)
    funcs, _ = build(c_file, compiler, flags, maspsx=maspsx, maspsx_args=maspsx_args, include=include, assembler=assembler)
    if name not in funcs:
        return f"{name}: not in the build (functions: {', '.join(funcs)})", False
    built, relocs = glued(funcs, name, len(target))
    pos, n, exact = compare(target, built, relocs)
    while len(built) > len(target) and built[-1] == 0:
        built = built[:-1]
    rows, eq = align(target, built, relocs)
    if exact:
        eq = n
    td, bd = disasm(target), disasm(built)
    where = "" if exact or eq == pos else f", {pos} in the same place"
    kind = None if exact else near_kind(target, built, relocs)
    tag = {"regs": " [near: registers only]", "order": " [near: same instructions, other order]"}.get(kind, "")
    lines = [f"{name}: {'MATCH' if exact else 'differs,'} {eq}/{n} words equal{where} ({compiler} {' '.join(flags)}{' llvm-mc' if assembler == 'llvm' else ''}){tag}"]
    for i, j in rows:  # left = original at its offset, right = build at its own; a gap is blank
        a = td[i] if i is not None else ""
        b = bd[j] if j is not None else ""
        m = ~MASK.get(relocs.get(j * 4), 0) & 0xFFFFFFFF if j is not None else 0
        same = i is not None and j is not None and (target[i] & m) == (built[j] & m)
        off = f"{i*4:4X}" if i is not None else "   -"
        boff = f"{j*4:4X}" if j is not None else "   -"
        lines.append(f"{' ' if same else '*'} {off}  {a:<34} {boff}  {b}")
    return "\n".join(lines), exact
