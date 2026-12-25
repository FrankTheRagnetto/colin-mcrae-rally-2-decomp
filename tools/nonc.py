#!/usr/bin/env python3
"""nonc.py <game> — proves, from the original assembly alone, the open pieces that are NOT C to rewrite:
ports/<game>/decomp/non-c.tsv, lines `PROG/func <tab> words <tab> kind <tab> why`. One rule per kind, 0 AI:
  pad   one word, all zero, that nothing in the game refers to (filler between two functions)
  data  words the splitter read as code: no `jr $ra` inside, never the target of a jal/j (only read/written, or unused)
  asm   hand-written assembler, by one of two marks a C compiler never leaves:
        A  an instruction gcc does not emit (trapping add/addi/sub/neg, coprocessor ctc2…: the disassembler's own
           «handwritten instruction» mark)
        B  a leaf (no jal) that uses a $t register while $v1 is never written (gcc fills $v0,$v1 before any $t)
        C  a leaf that uses a $t register while none of $a0-$a3 is touched
        D  $ra stored to or loaded from anywhere but the stack (setjmp, the Sony patch routines that park it in a global)
        E  the entry reads $v0, $v1 or a $t register before anything writes it (a fragment that lives on its caller's registers)
  macro C with one assembler macro of the Sony SDK in it, by the mark
        M  an instruction no C statement gives: the GTE coprocessor (lwc2 swc2 mfc2 mtc2 cfc2 ctc2 and its commands) or a
           `break` that is not gcc's own division check (6, 7). The C around it is clear; identical would need inline asm.
The control that makes A, B and C a proof: the same marks on every piece already IDENTICAL in C must hit 0.
Prints one line per piece (OK/FAIL + the rule), the control, and `N OK, 0 FAIL of N`; exit 1 on any FAIL or control hit.
--tsv FILE reads another list; --decomp DIR and --split PREFIX say where the C and the splits are (the public copy). --find lists the open pieces not yet in the file that the rules recognise (candidates, to add by hand)."""
import os, re, sys
kit = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
sys.path.insert(0, kit)
from psxkit import batch  # noqa: E402
W = os.path.expanduser("/tmp")
INS = re.compile(r"/\*\s*[0-9A-Fa-f]+\s+[0-9A-Fa-f]{8}\s+([0-9A-Fa-f]{8})\s*\*/\s*(.*)")
LOW = ("$v1", "$a0", "$a1", "$a2", "$a3")


def bodies(work):
    """→ ({name: [(word hex as stored, text)]}, whole asm text) of one program's split."""
    out, text = {}, []
    for root, _, files in os.walk(os.path.join(work, "asm")):
        for fn in sorted(files):
            if not fn.endswith(".s"):
                continue
            name = None
            for line in open(os.path.join(root, fn)):
                text.append(line); s = line.strip()
                if s.startswith("glabel "):
                    name = s.split()[1]; out[name] = []
                elif s.startswith("endlabel "):
                    name = None
                elif name and (m := INS.search(s)):
                    out[name].append((m.group(1), m.group(2)))
    return out, "".join(text)


def refs(name, texts):
    """→ (times it is a jal/j target, other mentions) over all programs' asm, its own glabel/endlabel lines apart."""
    calls = other = 0
    for t in texts:
        for line in re.findall(r"^.*\b%s\b.*$" % re.escape(name), t, re.M):
            s = line.strip()
            if s.startswith(("glabel ", "endlabel ")):
                continue
            if re.search(r"\*/\s*(jal|j)\s+%s\b" % re.escape(name), s):
                calls += 1
            else:
                other += 1
    return calls, other


GTE = r"\b(lwc2|swc2|mfc2|mtc2|cfc2|ctc2|cop2|rtps|rtpt|nclip|avsz3|avsz4|mvmva|dpcs|dpct|dpcl|intpl|ncs|nct|ncds|ncdt|nccs|ncct|cc|cdp|sqr|op|gpf|gpl)\b"
FREE = re.compile(r"\$(?:v[01]|t\d)\b")


def mark(body):
    """→ 'A'…'E', 'M' or '' for a function body: the marks of hand-written assembler (A-E) and of an SDK macro (M)."""
    txt = "\n".join(t for _, t in body)
    if "handwritten instruction" in txt:
        return "A"
    code = re.sub(r"/\*.*?\*/", "", txt)
    if any(m.group(1) != "$sp" for m in re.finditer(r"\b[sl]w\s+\$ra,.*\((\$\w+)\)\s*$", code, re.M)):
        return "D"
    first = [re.split(r"[\s,()]+", l.strip()) for l in code.split("\n") if l.strip() and not l.strip().startswith((".", "alabel"))][:1]
    if first and first[0][0] in ("lw", "lh", "lhu", "lb", "lbu", "addu", "addiu", "andi", "ori", "sll", "srl", "sra", "subu", "or", "and", "slt", "sltu", "slti", "sltiu") \
            and any(FREE.fullmatch(r) for r in first[0][2:]):
        return "E"
    if re.search(GTE, code) or any(c not in ("6", "7") for c in re.findall(r"\bbreak\s+([^\n]*?)\s*$", code, re.M)):
        return "M"
    if re.search(r"\bjal\b|\bjalr\b", code) or not re.search(r"\$t\d", code):
        return ""
    ins = [re.split(r"[\s,]+", l.strip()) for l in code.split("\n") if l.strip() and not l.strip().startswith((".", "alabel"))]
    stores = ("sw", "sh", "sb", "swl", "swr", "jr", "j", "beq", "bne", "beqz", "bnez", "blez", "bgtz", "bltz", "bgez", "mult", "multu", "div", "divu", "mthi", "mtlo")
    written = {i[1] for i in ins if len(i) > 1 and i[0] not in stores}
    if "$v1" not in written:
        return "B"
    if not any(r in code for r in ("$a0", "$a1", "$a2", "$a3")):
        return "C"
    return ""


def kind_of(name, body, texts):
    """→ (kind, rule in words) the rules give this piece, or ('', why not)."""
    calls, other = refs(name, texts)
    if len(body) == 1 and body[0][0] == "00000000" and not calls and not other:
        return "pad", "one zero word, referred to by nothing"
    jr = any(re.match(r"jr\s+\$ra", t) for _, t in body)
    if not jr and not calls:
        return "data", f"no jr $ra, never called ({other} read/write mentions)"
    m = mark(body)
    if m == "M":
        return "macro", "M: GTE or break instruction of an SDK assembler macro"
    if m:
        return "asm", {"A": "A: instructions gcc never emits", "B": "B: $t used, $v1 never written", "C": "C: $t used, $a0-$a3 untouched",
                       "D": "D: $ra kept outside the stack", "E": "E: entry reads a register nothing wrote"}[m]
    return "", f"no rule fits (jr $ra {jr}, called {calls}, mentions {other})"


def main():
    game = sys.argv[1]; opt = lambda k, d: sys.argv[sys.argv.index(k) + 1] if k in sys.argv else d
    dec = opt("--decomp", os.path.join(kit, "ports", game, "decomp")); split = opt("--split", os.path.join(W, game + "_"))  # folder prefix of the splits
    tsv = sys.argv[sys.argv.index("--tsv") + 1] if "--tsv" in sys.argv else os.path.join(dec, "non-c.tsv")
    progs = sorted(p for p in os.listdir(dec) if os.path.exists(os.path.join(dec, p, "matched.tsv")))
    B, T = {}, {}
    for p in progs:
        B[p], T[p] = bodies(split + p)
    texts = list(T.values())
    rows = [l.rstrip("\n").split("\t") for l in open(tsv) if l.strip() and not l.startswith("#")]
    listed = {r[0] for r in rows}
    done = {p: {l.split("\t")[0] for l in open(os.path.join(dec, p, "matched.tsv")) if l.startswith("func_")} for p in progs}
    if "--find" in sys.argv:
        for p in progs:
            for n, b in sorted(B[p].items()):
                if n.startswith("func_") and n not in done[p] and f"{p}/{n}" not in listed:
                    k, why = kind_of(n, b, texts)
                    if k:
                        print(f"{p}/{n}\t{len(b)}\t{k}\t{why}")
        return
    ok = bad = 0
    for piece, words, kind, *_ in rows:
        p, n = piece.split("/")
        if n in done[p]:
            print(f"FAIL {piece}: listed as {kind} but saved as identical C"); bad += 1; continue
        k, why = kind_of(n, B[p].get(n, []), texts)
        good = k == kind and len(B[p].get(n, [])) == int(words)
        print(f"{'OK  ' if good else 'FAIL'} {piece}\t{words}\t{kind}\t{why}" + ("" if good else f"  (rules say: {k or 'C?'}, {len(B[p].get(n, []))} words)"))
        ok += good; bad += not good
    hits = [f"{p}/{n}:{mark(B[p][n])}" for p in progs for n in sorted(done[p]) if n in B[p] and mark(B[p][n])]
    total = sum(len(done[p]) for p in progs)
    print(f"control: marks A-E, M on the {total} pieces identical in C: {len(hits)} hits {' '.join(hits[:12])}")
    print(f"{ok} OK, {bad} FAIL of {len(rows)}")
    sys.exit(1 if bad or hits else 0)


if __name__ == "__main__":
    main()
