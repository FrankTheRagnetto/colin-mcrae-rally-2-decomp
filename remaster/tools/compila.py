"""compila.py — our C (src/) as PlayStation code at a fixed address: clang, then a very small linker.

A name func_XXXXXXXX or D_XXXXXXXX is that address of the game. link() also refuses code the real console would run
wrong: the first PlayStation processor gives a loaded value only one instruction later, and must not start a
multiplication or division in the two instructions after reading the result of the last one.
"""
import os, re, struct, subprocess, tempfile
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FLAGS = ("-target mipsel-none-elf -march=mips1 -msoft-float -mno-abicalls -fno-pic -G0 -Oz -ffreestanding -fno-builtin "
         "-mno-check-zero-division -fno-asynchronous-unwind-tables -std=gnu11 -Wall -Werror").split()
SONY = {"ExitCriticalSection": 0x8002A8C4, "FlushCache": 0x8002A934, "EnterCriticalSection": 0x8002AB54, "VSync": 0x8002A944}


def reads(w):
    """the registers an instruction reads"""
    op, rs, rt, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 63
    if op == 0:
        if fn in (0, 2, 3):
            return {rt}
        if fn in (8, 9, 0x11, 0x13):
            return {rs}
        return set() if fn in (0x10, 0x12, 12, 13) else {rs, rt}
    if op in (2, 3, 15):
        return set()
    if op in (4, 5) or 0x28 <= op <= 0x2E:
        return {rs, rt}
    return {rs}


def check(code, base, size, name):
    w = struct.unpack("<%dI" % (size // 4), code[:size])
    bad = []
    for i, x in enumerate(w):
        after = [i + 1]
        if i:                                    # in the slot after a jump: what comes next is where it goes
            j = w[i - 1]
            op = j >> 26
            if op in (1, 4, 5, 6, 7):
                off = (j & 0xFFFF) - ((j & 0x8000) << 1)
                after.append(i + off)
            elif op in (2, 3):
                t = ((j & 0x3FFFFFF) << 2 | 0x80000000) - base
                after = [t // 4] if 0 <= t < size else []
            elif op == 0 and j & 63 in (8, 9):
                after = []
        if 0x20 <= x >> 26 <= 0x26 and (x >> 16) & 31:
            for k in after:
                if 0 <= k < len(w) and (x >> 16) & 31 in reads(w[k]):
                    bad.append("%s+0x%X: a loaded value is used at once" % (name, i * 4))
        if x >> 26 == 0 and x & 63 in (0x10, 0x12):
            for k in {i + 1, i + 2} | {a + d for a in after for d in (0, 1)}:
                if 0 <= k < len(w) and w[k] >> 26 == 0 and 0x18 <= w[k] & 63 <= 0x1B:
                    bad.append("%s+0x%X: multiplication too soon after a result" % (name, i * 4))
    if bad:
        raise SystemExit("\n".join(bad))


def link(source, base, room, given=None, fast=False):
    """fast = as quick as it can be instead of as small
    -> (bytes to put at `base`, {name: address}); stops if they are more than `room`"""
    with tempfile.TemporaryDirectory() as d:
        obj = os.path.join(d, "o.o")
        subprocess.run([os.environ.get("CLANG", "clang"), *[("-O2" if fast and f == "-Oz" else f) for f in FLAGS], "-c", os.path.join(ROOT, "src", source), "-o", obj], check=True)
        e = open(obj, "rb").read()
    shoff, = struct.unpack_from("<I", e, 0x20)
    n, names = struct.unpack_from("<HH", e, 0x30)
    sec = [struct.unpack_from("<10I", e, shoff + 40 * i) for i in range(n)]
    text = lambda table, o: e[sec[table][4] + o:e.index(b"\0", sec[table][4] + o)].decode()
    out, at = bytearray(), {}
    code_size = 0
    for wanted in (4, 2, 1, "bss"):              # code, constants, data, zeroes
        for i, s in enumerate(sec):
            kind = "bss" if s[1] == 8 else 4 if s[2] & 4 else 1 if s[2] & 1 else 2
            if not s[2] & 2 or not s[5] or kind != wanted or text(names, s[0]).startswith((".reginfo", ".MIPS")):
                continue
            out += bytes(-len(out) % max(4, s[8]))
            at[i] = len(out)
            out += bytes(s[5]) if s[1] == 8 else e[s[4]:s[4] + s[5]]
            if wanted == 4:
                code_size = len(out)
    out += bytes(-len(out) % 4)
    tab = next(s for s in sec if s[1] == 2)
    syms, where = [], {}
    for o in range(tab[4], tab[4] + tab[5], 16):
        name, value, _, info, _, shn = struct.unpack_from("<IIIBBH", e, o)
        name = text(tab[6], name)
        known = {**SONY, **(given or {})}
        if shn in at:
            v = base + at[shn] + value
            where[name] = v
        elif name in known:
            v = known[name]
        elif re.fullmatch(r"(func|D)_[0-9A-F]{8}", name):
            v = int(name[-8:], 16)
        elif not name or shn >= 0xFF00 or shn:
            v = None
        else:
            raise SystemExit("%s: nobody knows where %s is" % (source, name))
        syms.append(v)
    for s in sec:
        if s[1] != 9 or s[7] not in at:
            continue
        highs = []
        for o in range(s[4], s[4] + s[5], 8):
            off, info = struct.unpack_from("<II", e, o)
            p, kind, v = at[s[7]] + off, info & 0xFF, syms[info >> 8]
            w, = struct.unpack_from("<I", out, p)
            low = (w & 0xFFFF) - ((w & 0x8000) << 1)
            if kind == 2:
                w = (w + v) & 0xFFFFFFFF
            elif kind == 4:
                w = w & 0xFC000000 | (((w & 0x3FFFFFF) << 2) + v >> 2) & 0x3FFFFFF
            elif kind == 5:
                highs.append((p, info >> 8))
                continue
            elif kind == 6:
                for hp, hs in [h for h in highs if h[1] == info >> 8]:
                    hw, = struct.unpack_from("<I", out, hp)
                    if hw & 0xFFFF0000 == hw or hw & 0xFFFF < 0x8000:
                        full = ((hw & 0xFFFF) << 16) + low + v
                        struct.pack_into("<I", out, hp, hw & 0xFFFF0000 | (full + 0x8000 >> 16) & 0xFFFF)
                highs = [h for h in highs if h[1] != info >> 8]
                w = w & 0xFFFF0000 | (low + v) & 0xFFFF
            else:
                raise SystemExit("%s: relocation %d not known" % (source, kind))
            struct.pack_into("<I", out, p, w)
        if highs:
            raise SystemExit("%s: a high half without its low half" % source)
    check(bytes(out), base, code_size, source)
    if len(out) > room:
        raise SystemExit("%s: %d bytes, room for %d" % (source, len(out), room))
    return bytes(out), where


def jal(address):
    return struct.pack("<I", 3 << 26 | (address & 0xFFFFFFF) >> 2)
