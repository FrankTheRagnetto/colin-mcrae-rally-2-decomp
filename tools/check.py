#!/usr/bin/env python3
"""check.py <work folder> [--jobs N] — step 3 of ../check.sh: every C file of decomp/ against the original, program by program.
Each file is compiled with the flags written in matched.tsv, its symbols are resolved to addresses, and the full 32-bit
words are compared (strict_syms.py). Then the pieces that are not C (non-c.tsv, if the game has one) are proven from the
original assembly (nonc.py). Exit 0 only if everything is identical."""
import json, multiprocessing, os, re, struct, subprocess, sys
here = os.path.dirname(os.path.abspath(__file__)); repo = os.path.dirname(here)
sys.path[:0] = [here, repo]


def programs():
    rows = [l.split() for l in open(os.path.join(repo, "programs.txt"))]
    return [r[1] for r in rows if r and r[0] == "program"]


def folder(prog):
    d = os.path.join(repo, "decomp", prog)
    return d if os.path.isdir(d) else os.path.join(repo, "decomp")


def image(work):
    """read(address, size) of the original program: a PS-X EXE (header 0x800) or a raw overlay (address in report.json)."""
    rep = json.load(open(os.path.join(work, "report.json")))
    exe = open(os.path.join(work, os.path.basename(rep["executable"])), "rb").read()
    head = 0x800 if exe[:8] == b"PS-X EXE" else 0
    base = struct.unpack_from("<I", exe, 0x18)[0] if head else int(rep["load_address"], 16)

    def read(a, n):
        o = a - base + head
        return exe[o:o + n] if head <= o and o + n <= len(exe) else None
    return read


def one(prog, work, jobs):
    import recipes, strict_syms
    multiprocessing.set_start_method("fork")  # the workers inherit what is set here
    d = folder(prog); recipes.install({"DECOMP": d})
    cc = re.search(r"gcc ([\d.]+)", open(os.path.join(d, "matched.tsv")).readline()).group(1)
    build = strict_syms.build_obj
    strict_syms.build_obj = lambda c, flags, asm: build(c, flags, asm, cc=cc)
    strict_syms.image = image
    return strict_syms.main([os.path.join(work, prog), d, os.path.join(work, f"check-{prog}.tsv"), "--jobs", str(jobs)])


def main():
    work = os.path.abspath(sys.argv[1]); jobs = sys.argv[sys.argv.index("--jobs") + 1] if "--jobs" in sys.argv else os.cpu_count()
    if "--one" in sys.argv:
        return one(sys.argv[sys.argv.index("--one") + 1], work, jobs)
    ok = files = 0
    for p in programs():
        r = subprocess.run([sys.executable, __file__, work, "--one", p, "--jobs", str(jobs)], capture_output=True, text=True)
        m = re.search(r"(\d+) STRICT-OK, \d+ DIFF, \d+ UNCHECKED of (\d+) pieces", r.stdout)
        if not m:
            sys.exit(f"{p}: the check did not finish\n{r.stdout}{r.stderr[-3000:]}")
        a, b = map(int, m.groups()); ok += a; files += b
        print(f"{p:<10}{a:>6} identical of {b}" + ("" if a == b else f"   <- see {work}/check-{p}.tsv"), flush=True)
    print(f"{'TOTAL':<10}{ok:>6} identical of {files}")
    bad = ok != files or not files
    if os.path.exists(os.path.join(repo, "decomp", "non-c.tsv")):
        r = subprocess.run([sys.executable, os.path.join(here, "nonc.py"), "game", "--decomp", os.path.join(repo, "decomp"),
                            "--split", work + os.sep], capture_output=True, text=True)
        last = r.stdout.strip().split("\n")[-1]
        print(f"not C, proven from the original assembly: {last}"); bad |= r.returncode != 0
    print("ALL IDENTICAL" if not bad else "NOT ALL IDENTICAL")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
