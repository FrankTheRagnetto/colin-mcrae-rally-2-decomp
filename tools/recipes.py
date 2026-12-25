"""recipes.py — more than one build recipe inside one program, any game (Colin McRae's main program holds
Sony-library-style code that is identical with gcc 2.7.2 and NO maspsx, the rest with gcc 2.8.1 + maspsx).
A recipe is a flag set that may carry three words that are not gcc flags: `cc=<version>` (another compiler), `nomaspsx`
(gcc drives its own assembler) and, with it, `sonyas` (psxkit.match.sony_as between the two: the nops as 2.6 adds). They are written in matched.tsv's flags column like any flag, and listed, one set per
line, in <DECOMP>/recipes.txt (extra sets tried after the standard ones).
install(conf) makes psxkit.match.build understand the words and psxkit.batch try the extra sets, without changing
either file: call it before batch.main / strict_syms.main (their workers are forked and inherit it)."""
import os
from psxkit import batch, match

WORDS = ("nomaspsx", "sonyas")


def extra_sets(decomp):
    p = os.path.join(decomp, "recipes.txt")
    return [tuple(l.split()) for l in open(p) if l.strip() and not l.startswith("#")] if os.path.exists(p) else []


def install(conf):
    orig = match.build

    def build(c_file, compiler="gcc-2.7.2-psx", flags=("-O2", "-G8"), **kw):
        cc = next((f[3:] for f in flags if f.startswith("cc=")), None)
        if cc:
            compiler = f"gcc-{cc}-psx"
        if "nomaspsx" in flags:
            kw["maspsx"] = False
            if kw.get("assembler", "as") != "as":
                raise RuntimeError("compile: nomaspsx has one assembler only")
        if "sonyas" in flags:
            if "nomaspsx" not in flags:
                raise RuntimeError("compile: sonyas goes with nomaspsx")
            kw["assembler"] = "sonyas"
        return orig(c_file, compiler, tuple(f for f in flags if f not in WORDS and not f.startswith("cc=")), **kw)
    match.build = build
    batch.SETS = list(batch.SETS) + [s for s in extra_sets(conf["DECOMP"]) if s not in batch.SETS]
