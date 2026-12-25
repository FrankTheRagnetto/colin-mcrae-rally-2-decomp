#!/usr/bin/env python3
"""build.py — our version of Colin McRae Rally 2.0, from your own disc (USA, SLUS-01222), in one go.

    python3 remaster/build.py "/path/to/Colin McRae Rally 2.0 (USA).cue"

Your disc is only read. The new one comes out in remaster/build/disco/. It holds the original game: never share it.
If blender or clang are not in the PATH, say where they are in the variables BLENDER and CLANG.
"""
import os, re, shutil, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
BUILD = os.path.join(HERE, "build")
MODEL = os.path.join(HERE, "cars", "panda", "panda.glb")
# the Panda five times: whole, then with this share of its triangles, for the files used far away (tools/auto.py, LEVELS)
MODELS = [("panda", None), ("panda-d", "body=0.65,wheel=0.25,glass=1"), ("panda-d3", "body=0.62,wheel=0.25,glass=1"),
          ("panda-e", "body=0.25,wheel=0.2,glass=0.5"), ("panda-f", "body=0.14,wheel=0.14,glass=0.4")]


def program(name, variable):
    """-> the path of a program we need, or None"""
    return shutil.which(os.environ.get(variable) or name)


def answer(*command):
    try:
        return subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors="replace").stdout
    except OSError as e:
        return str(e)


def missing():
    """-> (what is missing, in words, one line each; blender; clang)"""
    out = []
    blender, clang = program("blender", "BLENDER"), program("clang", "CLANG")
    if not blender:
        out.append("blender: not found. Install Blender (we use 5.3), or set BLENDER to its full path.")
    else:
        v = re.search(r"Blender (\d+)\.(\d+)", answer(blender, "--version"))
        if not v:
            out.append("blender: %s does not start." % blender)
        elif (int(v[1]), int(v[2])) < (4, 1):
            out.append("blender: this one is %s.%s, too old. We use 5.3." % (v[1], v[2]))
    if not clang:
        out.append("clang: not found. Install clang (LLVM), or set CLANG to its full path.")
    elif not re.search(r"^\s*mipsel\s", answer(clang, "--print-targets"), re.M):
        out.append("clang: this one cannot make PlayStation code (no mipsel target). Install the full LLVM and set CLANG to it.")
    for module, package in (("numpy", "numpy"), ("PIL", "pillow")):
        try:
            __import__(module)
        except ImportError:
            out.append("%s: not found. Install it with: python3 -m pip install %s (on Ubuntu: sudo apt install python3-%s)" % (package, package, "pil" if module == "PIL" else package))
    return out, blender, clang


def disc_problem(cue):
    """-> why this disc will not do, or None"""
    sys.path.insert(0, os.path.dirname(HERE))
    from psxkit.disc import Disc, DiscError
    if not cue.lower().endswith(".cue"):
        return "give the .cue file of the disc, not %s" % cue
    if not os.path.isfile(cue):
        return "there is no file %s" % cue
    try:
        with Disc(cue) as d:
            if d.mode != "MODE2/2352":
                return "the disc must be a raw copy (.cue and .bin, 2352 bytes a sector); this one is %s" % d.mode
            if not any(path == "/SLUS_012.22" for path, _, _ in d.files()):
                return "this is not Colin McRae Rally 2.0 USA (SLUS-01222): no file SLUS_012.22 on it. Other versions do not work."
    except (DiscError, OSError) as e:
        return "the disc cannot be read: %s" % e


def step(title, command, env):
    print("== " + title, flush=True)
    if subprocess.run(command, env=env).returncode:
        raise SystemExit("\nSTOPPED at: %s. The reason is in the lines just above." % title)


def main():
    if len(sys.argv) != 2 or sys.argv[1] in ("-h", "--help"):
        raise SystemExit(__doc__)
    cue = os.path.abspath(sys.argv[1])
    wrong, blender, clang = missing()
    problem = disc_problem(cue)
    if problem:
        wrong.append("disc: " + problem)
    if wrong:
        raise SystemExit("Cannot build yet:\n  " + "\n  ".join(wrong))
    env = dict(os.environ, BLENDER=blender, CLANG=clang)
    tool = lambda name: os.path.join(HERE, "tools", name)
    for name, share in MODELS:
        out = os.path.join(BUILD, name)
        step("model %s" % name, [blender, "-b", "--factory-startup", "--python-exit-code", "1", "--python", tool("panda_esporta.py"),
                                 "--", MODEL, out] + ([share] if share else []), env)
    step("the car's files", [sys.executable, tool("auto.py"), cue], env)
    step("the car's drawings", [sys.executable, tool("disegno.py")], env)
    step("the disc", [sys.executable, tool("disco.py"), cue], env)
    print("\nDone. Open the .cue in %s with a PS1 emulator." % os.path.join(BUILD, "disco"))


if __name__ == "__main__":
    main()
