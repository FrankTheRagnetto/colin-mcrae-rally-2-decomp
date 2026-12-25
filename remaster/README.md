# Colin McRae Rally 2.0, our version

The PlayStation rally game with our own things in it: the Fiat Panda as a car, a new car page that changes car at
once, records for every car, drivers with real names, a cleaner race screen, and straight to the menu when you switch
it on. It comes out as a disc that plays in a PS1 emulator. It lives on the branch `our-version` of [this
repo](https://github.com/FrankTheRagnetto/colin-mcrae-rally-2-decomp), next to the decompiled game it is built on.

**No files of the game in here.** You build it from your own disc (USA version, SLUS-01222). The disc that
comes out contains the original game: never share it, never upload it, never add it to this repo.

## Build it
You need `git`, `python3` with `numpy` and `pillow`, `clang`, and Blender (we use 5.3). About 1 GB of free disk space.
On Ubuntu: `sudo apt install git clang python3-numpy python3-pil`; elsewhere `python3 -m pip install numpy pillow`. Then:

```bash
git clone -b our-version https://github.com/FrankTheRagnetto/colin-mcrae-rally-2-decomp
cd colin-mcrae-rally-2-decomp
python3 remaster/build.py "/path/to/Colin McRae Rally 2.0 (USA).cue"
```

If something is missing, or the disc is not the right one, it says so before it starts. Your disc is only read. At the
end, the line that starts with `DISCO` says where the new one is: `remaster/build/disco/`.

**Windows: nobody has tried it yet.** We build on Linux. Nothing in the scripts is made only for Linux, so it may work as it is
(type `python` instead of `python3`); if Blender or clang are not found, put their full path in the variables `BLENDER`
and `CLANG`. The other way is [WSL](https://learn.microsoft.com/windows/wsl/install) (Ubuntu). If a step fails, open an
issue with what it printed.

**Mac: not tried either.** Apple's own clang can't make PlayStation code: install LLVM and point `CLANG` to it.

## Play it
Open `remaster/build/disco/Colin McRae Rally 2.0 - our version.cue` in a PS1 emulator (we use the PCSX ReARMed core).
Records save themselves on the memory card. A moment saved in the emulator with an older disc freezes on a new one:
start from the menu.

**The sharp look.** The disc is the same; the emulator draws it finer. These are the options we play with, on a Raspberry Pi 4 (PCSX ReARMed
core, the `.opt` file of the game):

```
pcsx_rearmed_neon_enhancement_enable = "enabled"
pcsx_rearmed_dithering = "disabled"
pcsx_rearmed_rgb32_output = "enabled"
pcsx_rearmed_psxclock = "80"
```

The first doubles the definition, the last keeps a race with six cars smooth. On other devices we haven't tried them.

## Add your own car: what's true today
There's no "add a car" button yet. The Panda is the only car we've put in, and the scripts are made for its model.

- The game has room for 21 cars and no more: a new one takes the place of another car's paint. The Panda took the third
  paint of the Lancia Integrale.
- It starts from one of the game's own cars. The Panda has the size of the Mini, the engine and weight of the Peugeot 205, and
  a grip of its own (`remaster/src/panda.c`: GRAB, MOST and CALM are the knobs).
- The Panda is about 1,000 triangles up close; each picture on it has at most 16 colours. The game accepts at most
  341 corners in one piece, and nothing finer than 3 cm shows.

So today: make the model in Blender (body, glass and four wheels as separate objects), put the `.glb` in
`remaster/cars/<your car>/` in a proposal, and write which paint it should replace and which car it should drive like.
We put it in the game together. Only models you made yourself, or are free to share. No real number plates.

## Propose a change
You work on your own copy, so you can't break ours. With [git](https://git-scm.com) and [GitHub CLI](https://cli.github.com), once:

```bash
gh auth login
gh repo fork FrankTheRagnetto/colin-mcrae-rally-2-decomp --clone
cd colin-mcrae-rally-2-decomp
git checkout --track origin/our-version
```

Then a new branch for every car, map or menu, always started from `our-version`:

```bash
git checkout our-version
git pull upstream our-version
git checkout -b my-car
# change things, build, play it
git add -A
git commit -m "What changed, in one line"
git push -u origin my-car
gh pr create --repo FrankTheRagnetto/colin-mcrae-rally-2-decomp --base our-version
```

The last command sends the proposal. We try it, then we add it or answer you there. What gets in goes into
`our-version`, so every disc built from it has everything together. One idea per proposal; a screenshot helps.

## What's free, what isn't
- **Free, go wild:** cars, colours, menus, screens, bugs, tools.
- **Ask first:** what the game is about and how it should feel. Those ideas are ours to decide; agents ask, they don't invent.
- **Never in here:** discs, files taken from the game, memory cards, saved moments.

## For your agents
Read [docs/how-it-works.md](docs/how-it-works.md) before touching anything: where our code sits in memory, what a car file
is, the traps. How the original game works: [INSIDE.md](../INSIDE.md).
`src/` is our C, `tools/` makes the pieces and the disc, `cars/` holds the models, `build.py` runs it all.
