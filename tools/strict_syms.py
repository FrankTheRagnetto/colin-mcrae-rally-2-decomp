#!/usr/bin/env python3
"""strict_syms.py <split work> <c dir> <out.tsv> [--jobs N] [--only func_X,...] — is a MATCH identical SYMBOLS INCLUDED?
psxkit.match masks the bits a relocation fills (call targets, %hi/%lo of globals): a piece that calls the wrong function
or reads the wrong global still says MATCH. Here each piece is built as batch does (flags of <c dir>/matched.tsv; a piece
not listed there tries batch's four sets), every relocation is resolved to an absolute address the way a MIPS linker
does, and the full 32-bit words are compared with the original's.
Addresses: func_/D_/jtbl_ names carry them; the others come from the split (symbol_addrs.txt, undefined_*_auto.txt, the
labels of asm/); a <c dir>/symbol_addrs.txt (batch.aliases) gives the address of the functions the C calls by name.
What the piece defines itself sits relative to the piece. Its own data sections (switch tables, strings)
have no address in the C: the original's code says where, one base per section, and the bytes there must be the same.
Out: piece, STRICT-OK | DIFF | UNCHECKED, first differing word, all its wrong symbols. Exit 0 only if no DIFF."""
import argparse
import collections
import os
import re
import struct
import sys
from concurrent.futures import ProcessPoolExecutor

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
from psxkit import batch, match  # noqa: E402

R32, R26, HI, LO, GP = 2, match.R_MIPS_26, match.R_MIPS_HI16, match.R_MIPS_LO16, match.R_MIPS_GPREL16
KIND = {R32: "word", R26: "jal", HI: "%hi", LO: "%lo", GP: "%gp_rel"}
NAMED = re.compile(r"^(?:func|D|jtbl)_([0-9A-Fa-f]{8})$")
Rel = collections.namedtuple("Rel", "off type sym")            # sym: index in Obj.syms
Sym = collections.namedtuple("Sym", "name value shndx")
Sec = collections.namedtuple("Sec", "name type data size rels")
SHN_ABS, NOBITS = 0xFFF1, 8


def s16(x):
    return (x & 0xFFFF ^ 0x8000) - 0x8000


def parse(data):
    """{section index: Sec}, [Sym] of an ELF32 little-endian object."""
    shoff, = struct.unpack_from("<I", data, 0x20)
    esz, num, strx = struct.unpack_from("<HHH", data, 0x2E)
    hs = [struct.unpack_from("<10I", data, shoff + i * esz) for i in range(num)]
    nm = lambda off, tab: data[tab[4] + off:data.index(b"\0", tab[4] + off)].decode()
    secs, syms = {}, []
    for i, h in enumerate(hs):
        if h[1] == 2:
            for k in range(h[5] // 16):
                n, v, _, _, _, x = struct.unpack_from("<IIIBBH", data, h[4] + k * 16)
                syms.append(Sym(nm(n, hs[h[6]]), v, x))
        secs[i] = Sec(nm(h[0], hs[strx]), h[1], b"" if h[1] == NOBITS else data[h[4]:h[4] + h[5]], h[5], [])
    for h in hs:
        if h[1] == 9:
            for k in range(h[5] // 8):
                off, inf = struct.unpack_from("<II", data, h[4] + k * 8)
                secs[h[7]].rels.append(Rel(off, inf & 0xFF, inf >> 8))
    return secs, syms


def text_his(asm, rels, syms):
    """{offset: addend} of the HI16 relocations, read from the assembler text the object came from. The object cannot
    always say: GCC puts a `lui %hi(X)` in a branch's delay slot with its %lo elsewhere (func_8005FBD4: the next %lo in
    the file belongs to X+0xB00), and `as` keeps no low half in the lui. Only when the %hi of the text and the relocations
    are the same list, name by name; otherwise {} and the HI16 pairs with a LO16. A local symbol is left out."""
    said = re.findall(r"%hi\(\s*([\w.$]+)\s*([+-]\s*(?:0x[0-9A-Fa-f]+|\d+))?\s*\)", re.sub(r"#.*", "", asm))
    said = [(batch.ALIAS.get(n, n), a) for n, a in said]
    his = sorted((r for r in rels if r.type == HI), key=lambda r: r.off)
    if len(said) != len(his):
        return {}
    out = {}
    for (name, add), r in zip(said, his):
        s = syms[r.sym]
        if s.name == name and s.shndx == 0:
            out[r.off] = int(add.replace(" ", ""), 0) if add else 0
        elif s.shndx == 0:
            return {}
    return out


def addends(words, rels, his=None):
    """[(Rel, addend)] in table order; REL keeps the addend in the instruction. A HI16 takes the addend the assembler
    text gives (`his`, see text_his), else its low half from the next LO16 of the same symbol (several HI16 may share
    one), else from the earlier ones when they all agree; None = nothing says it. `words`: offset -> word."""
    out, his = [], his or {}
    for i, r in enumerate(rels):
        w = words(r.off)
        if r.type == R32:
            a = w
        elif r.type == R26:
            a = (w & 0x03FFFFFF) << 2
        elif r.type == HI:
            lo = next((q for q in rels[i + 1:] if q.type == LO and q.sym == r.sym), None)
            lows = {s16(words(q.off)) for q in rels if q.type == LO and q.sym == r.sym}
            low = s16(words(lo.off)) if lo else lows.pop() if len(lows) == 1 else None
            a = his[r.off] if r.off in his else None if low is None else ((w & 0xFFFF) << 16) + low
        else:
            a = s16(w)
        out.append((r, a))
    return out


def fill(word, rtype, addr):
    """The instruction with the relocated address in place. %hi carries: %lo is added signed."""
    if rtype == R32:
        return addr & 0xFFFFFFFF
    if rtype == R26:
        return word & 0xFC000000 | addr >> 2 & 0x03FFFFFF
    if rtype == HI:
        return word & 0xFFFF0000 | (addr + 0x8000) >> 16 & 0xFFFF
    if rtype == LO:
        return word & 0xFFFF0000 | addr & 0xFFFF
    raise ValueError(rtype)


def orig_addrs(target, rels):
    """{offset: the address the original has there}: jal target; hi+lo pair (the pairs of the BUILD's relocations)."""
    out, hi = {}, {}
    at = lambda off: target[off // 4]
    for i, r in enumerate(rels):
        if r.type == R26:
            out[r.off] = 0x80000000 | (at(r.off) & 0x03FFFFFF) << 2
        elif r.type == HI:
            lo = next((q for q in rels[i + 1:] if q.type == LO and q.sym == r.sym), None)
            hi[r.sym] = (at(r.off) & 0xFFFF) << 16
            if lo:
                out[r.off] = hi[r.sym] + s16(at(lo.off)) & 0xFFFFFFFF
        elif r.type == LO and r.sym in hi:
            out[r.off] = hi[r.sym] + s16(at(r.off)) & 0xFFFFFFFF
    return out


def split_syms(work):
    """name -> address, from the split's own files."""
    out = {}
    for fn in ("undefined_syms_auto.txt", "undefined_funcs_auto.txt", "symbol_addrs.txt"):
        p = os.path.join(work, fn)
        if os.path.exists(p):
            for m in re.finditer(r"^\s*([\w.$]+)\s*=\s*0x([0-9A-Fa-f]+)\s*;", open(p).read(), re.M):
                out[m.group(1)] = int(m.group(2), 16)
    return out


def split_index(work):
    """({function: (vram, words)}, {label: address}) from asm/, each .s read once (functions as batch.index does)."""
    funcs, labels = {}, {}
    for root, _, files in os.walk(os.path.join(work, "asm")):
        for fn in sorted(files):
            if not fn.endswith(".s"):
                continue
            name, body, wait = None, [], []
            for line in open(os.path.join(root, fn)):
                s = line.split()
                if s and s[0] in ("glabel", "endlabel"):
                    if name:
                        funcs[name] = match.body_words(body)
                    name, body = (s[1] if s[0] == "glabel" else None), []
                elif name:
                    body.append(line)
                if len(s) > 1 and s[0] in ("glabel", "alabel", "dlabel", "jlabel"):
                    wait.append(s[1])
                m = re.search(r"/\* [0-9A-F]+ ([0-9A-F]{8})\b", line)
                if m and wait:
                    labels.update(dict.fromkeys(wait, int(m.group(1), 16)))
                    wait = []
            if name:
                funcs[name] = match.body_words(body)
    return funcs, labels


def name_addr(name, table):
    m = NAMED.match(name)
    return int(m.group(1), 16) if m else table.get(name)


def image(work):
    """read(address, size) -> the original's bytes, None outside the file."""
    rep = open(os.path.join(work, "slus_014.64.yaml")).read() if os.path.exists(os.path.join(work, "slus_014.64.yaml")) else ""
    m = re.search(r"target_path:\s*(\S+)", rep)
    exe = open(os.path.join(work, m.group(1) if m else "SLUS_014.64"), "rb").read()
    base, = struct.unpack_from("<I", exe, 0x18)

    def read(a, n):
        o = a - base + 0x800
        return exe[o:o + n] if 0x800 <= o and o + n <= len(exe) else None
    return read


def check(obj, asm, name, vram, target, built, table, read):
    """(verdict, first detail, [every wrong reference]) of one built piece whose masked words already match."""
    secs, syms = parse(obj)
    syms = [s._replace(name=batch.ALIAS.get(s.name, s.name)) for s in syms]
    ti = next(i for i, s in secs.items() if s.name == ".text")
    text = secs[ti]
    start = next(s.value for s in syms if s.name == name and s.shndx == ti)
    raw = list(struct.unpack_from(f"<{len(text.data) // 4}I", text.data))
    n = len(target)
    if raw[start // 4:start // 4 + n] != built[:n]:
        return "UNCHECKED", "the piece is not one stretch of .text", []
    funcs = sorted((s.value, s.name) for s in syms if s.shndx == ti and NAMED.match(s.name))
    # GCC writes text relocations of the whole file; pairs are looked up inside the piece only
    rels = [r._replace(off=r.off - start) for r in text.rels if start <= r.off < start + 4 * n]
    orig = orig_addrs(target, rels)
    his = {o - start: a for o, a in text_his(asm, text.rels, syms).items()}
    bases, bad, unk = {}, [], []

    def text_addr(off):
        if start <= off < start + 4 * n:
            return vram + off - start
        f = [x for x in funcs if x[0] <= off]
        return name_addr(f[-1][1], table) + off - f[-1][0] if f else None

    def resolve(sym, add, where=None):
        """(address, label, why not)"""
        s = syms[sym]
        label = (s.name or (secs[s.shndx].name if s.shndx in secs else "?")) + (f"+0x{add:X}" if add > 0 else f"-0x{-add:X}" if add else "")
        if s.shndx == SHN_ABS:
            return s.value + add, label, None
        if s.shndx == ti:
            # the addend selects the place for a section symbol; a named one is a place of its own
            a = text_addr(s.value + add) if not s.name or s.name == ".text" else text_addr(s.value)
            a = a if a is None or not s.name or s.name == ".text" else a + add
            return a, label, None if a is not None else f"no address for {label}"
        if s.shndx in secs and s.shndx:
            off = s.value + add
            if s.shndx not in bases:
                if where not in orig:
                    return None, label, f"no address for {label}"
                bases[s.shndx] = orig[where] - off & 0xFFFFFFFF
            return bases[s.shndx] + off, f"{secs[s.shndx].name}+0x{off:X}", None
        a = name_addr(s.name, table)
        return (None, label, f"symbol {s.name} not in the split") if a is None else (a + add & 0xFFFFFFFF, label, None)

    def wrong(off, kind, label, addr, ow, oaddr):
        bad.append((off, f"+0x{off:X} {kind} {label} -> {addr:08X}, original word {ow:08X}" + (f" -> {oaddr:08X}" if oaddr is not None else "")))

    full = list(built[:n])
    seen = set()
    for r, add in addends(lambda o: built[o // 4], rels, his):
        seen.add(r.off)
        if r.type == GP:
            unk.append("gprel")
            continue
        if r.type not in KIND or add is None:
            unk.append(f"relocation type {r.type} at +0x{r.off:X}" if add is not None else f"%hi without %lo at +0x{r.off:X}")
            continue
        addr, label, why = resolve(r.sym, add, r.off)
        if why:
            unk.append(why)
            continue
        full[r.off // 4] = fill(built[r.off // 4], r.type, addr)
        if full[r.off // 4] != target[r.off // 4]:
            wrong(r.off, KIND[r.type], label, addr, target[r.off // 4], orig.get(r.off))
    for i in range(n):
        if i * 4 not in seen and full[i] != target[i]:
            bad.append((i * 4, f"+0x{i * 4:X} no relocation: built {full[i]:08X}, original word {target[i]:08X}"))
    # the piece's own data, where the original's code says it is: same bytes (pointers resolved) or not
    todo = list(bases)
    while todo:
        x = todo.pop()
        sec, base = secs[x], bases[x]
        if sec.type == NOBITS:
            unk.append(f"{sec.name}: defined in the piece, no bytes to compare")
            continue
        img = read(base, len(sec.data))
        if img is None:
            unk.append(f"{sec.name} at {base:08X} is outside the file")
            continue
        mine = bytearray(sec.data)
        word = lambda o: struct.unpack_from("<I", sec.data, o)[0]
        for r, add in addends(word, sec.rels):
            known = set(bases)
            addr, label, why = resolve(r.sym, add)
            todo += set(bases) - known
            if why or r.type != R32:
                unk.append(why or f"relocation type {r.type} in {sec.name}")
                mine[r.off:r.off + 4] = img[r.off:r.off + 4]
                continue
            struct.pack_into("<I", mine, r.off, addr & 0xFFFFFFFF)
        end = len(mine)
        while end and end > len(sec.data) - 16 and mine[end - 1] == 0:  # as pads a section to 16 bytes
            end -= 1
        for o in range(end):
            if mine[o] != img[o]:
                o &= ~3
                bad.append((1 << 30 | o, f"{sec.name}+0x{o:X} at {base + o:08X}: built {mine[o:o + 4].hex()}, original {img[o:o + 4].hex()}"))
                break
    bad.sort()
    if bad:
        return "DIFF", bad[0][1], [b[1] for b in bad]
    if unk:
        return "UNCHECKED", "; ".join(dict.fromkeys(unk)), []
    return "STRICT-OK", "", []


def build_obj(c_file, flags, asm, cc="2.95.2", margs=("--dont-expand-li",), include=()):
    """match.build, keeping the object file it throws away: (functions, object bytes, assembler text)."""
    kept, inner = [], match._function_words

    def keep(o, name):
        kept.append(open(o, "rb").read())
        return inner(o, name)
    match._function_words = keep
    try:
        funcs, text = match.build(c_file, f"gcc-{cc}-psx", flags, maspsx=True, maspsx_args=margs, include=include, assembler=asm)
    finally:
        match._function_words = inner
    return funcs, kept[0], text


CTX = {}


def setup(work, alias=None):
    batch.ALIAS.update(alias or {})
    CTX["funcs"], labels = split_index(work)
    CTX["table"] = {**labels, **split_syms(work)}
    CTX["read"] = image(work)


def one(job):
    name, c_file, sets = job
    vram, target = CTX["funcs"][name]
    why = "not in the build"
    for flags, asm in sets:
        try:
            funcs, obj, text = build_obj(c_file, flags, asm)
        except Exception as e:
            why = "build: " + " ".join(str(e).split())[-160:]
            continue
        funcs = batch.by_address(funcs)
        if name not in funcs:
            continue
        w, r = match.glued(funcs, name, len(target))
        eq, n, exact = match.compare(target, w, r)
        if not exact:
            why = f"not a MATCH even masked: {eq}/{n} ({' '.join(flags)} {asm})"
            continue
        try:
            return (name, *check(obj, text, name, vram, target, w, CTX["table"], CTX["read"]))
        except Exception as e:
            return name, "UNCHECKED", f"tool error {type(e).__name__}: {e}", []
    return name, "DIFF" if why.startswith("not a MATCH") else "UNCHECKED", why, []


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("work"); ap.add_argument("cdir"); ap.add_argument("out")
    ap.add_argument("--jobs", type=int, default=3); ap.add_argument("--only", default="")
    a = ap.parse_args(argv)
    a.work = os.path.expanduser(a.work)
    alias = batch.aliases(a.cdir)
    setup(a.work, alias)
    clash = sorted(n for n in alias if n in CTX["table"] and f"func_{CTX['table'][n]:08X}" != alias[n])
    if clash:
        sys.exit(f"symbol_addrs.txt gives another address to names the split already has: {', '.join(clash)}")
    listed, mt = {}, os.path.join(a.cdir, "matched.tsv")
    if os.path.exists(mt):
        for l in open(mt):
            p = l.rstrip("\n").split("\t")
            if len(p) > 2 and not l.startswith("#"):
                f = p[2].split()
                listed[p[0]] = [(tuple(x for x in f if x != "llvm"), "llvm" if "llvm" in f else "as")]
    every = [(f, s) for s in batch.ASSEMBLERS for f in batch.SETS]
    only = set(filter(None, a.only.split(",")))
    jobs, rows = [], []
    for fn in sorted(os.listdir(a.cdir)):
        name = fn[:-2]
        if not fn.endswith(".c") or only and name not in only:
            continue
        if name in CTX["funcs"]:
            jobs.append((name, os.path.join(a.cdir, fn), listed.get(name, every)))
        else:
            rows.append((name, "UNCHECKED", "not in the split", []))
    with ProcessPoolExecutor(a.jobs, initializer=setup, initargs=(a.work, alias)) as ex:
        rows += ex.map(one, jobs, chunksize=4)
    rows.sort()
    with open(a.out, "w") as f:
        f.write("# piece\tverdict\tfirst difference / why\tall differences\n")
        for name, v, d, al in rows:
            f.write(f"{name}\t{v}\t{d}\t{' | '.join(al)}\n")
    c = collections.Counter(r[1] for r in rows)
    print(f"{c['STRICT-OK']} STRICT-OK, {c['DIFF']} DIFF, {c['UNCHECKED']} UNCHECKED of {len(rows)} pieces -> {a.out}")
    return 1 if c["DIFF"] or not rows else 0


if __name__ == "__main__":
    sys.exit(main())
