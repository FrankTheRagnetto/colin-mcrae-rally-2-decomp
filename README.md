# Colin McRae Rally 2.0, decompiled

![A rally road made of squares, one for each function of the game](docs/road.svg)

This is the source code of **Colin McRae Rally 2.0** for the first PlayStation, written again from the disc.
It is not a remake and not a lookalike: compile it with the compilers of the time and you get **the same bytes that are on the 2000 disc**.

**It's finished.** 2,607 functions are C again, and every single one comes out identical. What's left was never C: hand-written assembler, counted apart (plus 6 tiny leftovers, confessed [below](#finished-precisely)).

There is nothing of the game in here: no disc, no graphics, no sounds. You bring your own copy.

## What we found inside

Twenty-six years later you can finally read how it works:

- **The arcade rivals are neural networks.** Small ones, already trained, with hand-written rules on top. In a PlayStation game from 2000.
- **The rally rivals don't exist.** Nobody is driving those stages: their times are made up before you start, from skill and luck.
- **On the super special, your opponent is a recording**, held back so that it finishes at the time already decided for it.
- **The weather forecast lies.** On purpose, sometimes.
- **8 bonus cheats and 15 secret names** are waiting in the driver name screen. One gives you a mirror mode, one a turbo, and with one the handbrake fires shots.
- **The all-trophies bonus car looks bugged:** the code asks for all *second* places. One win and it fails.
- **Rain is 17 drops**, drawn over and over. You never noticed.

The whole tour, in plain words, is in **[INSIDE.md](INSIDE.md)**. We read all this in the code; most of it hasn't been tried on the running game yet.

## What you can do with it

- **Read it.** 2,727 of the 2,796 pieces have a real name and a line that says what they do. No assembler needed.
- **Mod it.** Car weight, engines, grip, cameras, service time, rivals: INSIDE.md has a list called *What to mod first*, with the exact place of each number. 1,200 numbers and tables are listed in [decomp/data.tsv](decomp/data.tsv).
- **Build on it.** A port, a tool, a randomizer, a better AI, or just an answer to "how did they do that on a PS1?"
- **Compare it with the PC version**, which has its own decompilation (links below).

## The map of the game

| part | what it is | pieces |
|---|---|---|
| [The car](decomp/index/car.md) | How the car moves: engine, gears, steering, grip on each surface, suspension, crashes and damage. | 292 |
| [Tracks](decomp/index/track.md) | The stages themselves: the road, the ground under the wheels, scenery, checkpoints, and loading them from the disc. | 127 |
| [Race and timer](decomp/index/race.md) | The race loop that runs 30 times a second, the stopwatch, split times, penalties, start and finish. | 352 |
| [Other cars](decomp/index/ai.md) | The rival cars in arcade races and the ghost car. | 55 |
| [Camera](decomp/index/camera.md) | Where the view sits and how it follows the car. | 102 |
| [Race screen](decomp/index/hud.md) | What is drawn over the race: speed, gear, timer, co-driver arrows, map. | 51 |
| [Menus](decomp/index/menu.md) | Every screen outside the race: car and stage choice, service area, options, results. | 669 |
| [Saves](decomp/index/save.md) | Reading and writing the memory card: championship progress, best times, settings. | 148 |
| [Sound](decomp/index/sound.md) | Engine noise, effects, co-driver voice, music. | 91 |
| [Drawing](decomp/index/graphics.md) | Putting the 3D world on screen: models, textures, lighting, weather, dust, the hand-tuned drawing core. | 372 |
| [Controller](decomp/index/input.md) | Reading the pad, wheel and vibration. | 22 |
| [Replays](decomp/index/replay.md) | Recording a run and playing it back. | 28 |
| [Text](decomp/index/text.md) | Fonts, drawing words, the languages. | 38 |
| [Videos](decomp/index/movie.md) | Playing the intro and other film clips. | 6 |
| [Disc and files](decomp/index/loading.md) | Finding and reading files from the CD, unpacking them. | 44 |
| [Engine room](decomp/index/system.md) | Start-up, memory, timing, the plumbing that holds the game together. | 55 |
| [Maths](decomp/index/math.md) | Small number helpers: angles, vectors, random numbers. | 39 |
| [Sony's library](decomp/index/sony.md) | Ready-made code from Sony's PlayStation kit (drawing, sound, CD, pad, memory card). Not written by the game's team. | 305 |

## "Finished", precisely

The disc holds six programs: `SLUS` is the engine and never leaves the memory, the other five take turns.

| program | identical C | assembler | data | Sony, ready-made |
|---|---|---|---|---|
| `SLUS` | 745 | 91 | 4 | 81 |
| `BOOT` | 33 | 1 | 1 | 0 |
| `INTRO` | 14 | 1 | 1 | 0 |
| `SETUP` | 193 | 0 | 0 | 0 |
| `FRONTEND` | 531 | 0 | 0 | 1 |
| `GAME` | 1,091 | 0 | 7 | 1 |
| **total: 2,796** | **2,607** | **93** | **13** | **83** |

- **Identical C, 2,607:** each function compiles to the same instructions, calling the same functions and reading the same addresses. 198 of these are Sony library code that ended up inside the game; the other 2,409 are the game.
- **Assembler, 93:** 88 were written by hand in assembler (mostly the core that draws the road), so there is no C to get back. The other 5 are C wrapped around an assembler macro from Sony's kit. They are counted apart and listed in [non-c.tsv](decomp/non-c.tsv).
- **Data, 13:** a few numbers sitting among the code that look like functions.
- **Sony, ready-made, 83:** functions recognised by their fingerprint as Sony's own library.
- **The small print:** 6 short routines hide among the data where the tool that cuts the game apart doesn't see them (696 instructions, 0.3% of the code). They are read and named in data.tsv, not yet in C, and not in the table.
- Same bytes doesn't mean same text. Names and comments are ours, and here and there a line exists only to convince the compiler.

## Check it yourself

One command, on Linux, with your own disc (USA version, SLUS-01222). It needs `python3`, `git`, `curl`, `patch`, `clang` and `llvm`.

```bash
git clone https://github.com/FrankTheRagnetto/colin-mcrae-rally-2-decomp
cd colin-mcrae-rally-2-decomp
./check.sh "/path/to/Colin McRae Rally 2.0 (USA).cue"
```

It downloads the old compilers, takes the game apart from your disc (which is only read), compiles every file and compares it with the original. It ends like this:

```
TOTAL       2607 identical of 2607
not C, proven from the original assembly: 106 OK, 0 FAIL of 106
ALL IDENTICAL
```

Track 1 of the disc we used has sha1 `4d595880ebb6c6f7a2b63d9503b733f44b1ef230`.

## Where things are

- [INSIDE.md](INSIDE.md): how the game works, and where to start modding.
- `decomp/<PROGRAM>/`: the C, one file per function. The first line says what it does.
- [decomp/names.tsv](decomp/names.tsv), [decomp/data.tsv](decomp/data.tsv): every name and every number, with the proof.
- `check.sh`, `tools/`, `psxkit/`: the check, and our toolkit that opens the disc and rebuilds the programs.

For the curious: the game is GCC 2.8.1 `-O2`; the Sony library parts are mostly GCC 2.7.2. `matched.tsv` has the exact recipe of every function.

## How it was done

Automatic drafts with [m2c](https://github.com/matt-kempster/m2c), a pile of small tools, [decomp-permuter](https://github.com/simonlindholm/decomp-permuter), and then AI agents rewriting the stubborn ones, function by function.
Nobody has to trust the AI, or us: a file gets in only when its bytes are identical, with no inline assembler. The names and explanations are readings of the code, and each one says how sure we are.

## Friends and neighbours

- **[Super Shot Soccer, decompiled](https://github.com/FrankTheRagnetto/super-shot-soccer-decomp):** our other one. Football, with special shots.
- [CMR2Decomp](https://github.com/CMR2Decomp/CMR2Decomp) and [OpenCMR2](https://github.com/pablocpas/OpenCMR2): the **PC version** of this same game, decompiled and running on modern systems. Other people's work, and great.
- [maspsx](https://github.com/mkst/maspsx), [old-gcc](https://github.com/decompals/old-gcc), [splat](https://github.com/ethteck/splat): nothing here would exist without them.

Found something odd in the code, or made a mod? Open an issue, I want to see it.

*Not affiliated with or endorsed by Codemasters, Electronic Arts or Sony. Colin McRae Rally is a trademark of its owners.*
