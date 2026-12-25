# What's inside Colin McRae Rally 2.0

The whole game is taken apart into pieces, and what was C is readable C again. Each piece is one small job ("work out the grip of a wheel",
"draw the timer"). This page says what the pieces are for, how the game works, and where a mod would start.
- `decomp/names.tsv`: one line per piece: its real name, its system, what it does in plain words, how sure we are, the proof.
- `decomp/data.tsv`: the numbers and tables that matter (car weight, gear ratios, grip, service time), one fact per line.
- A piece is written PROGRAM/address, for example GAME/8008C50C. Programs: SLUS (always in memory: the engine), GAME (the
  race), FRONTEND (menus), SETUP (service area), BOOT (power-on), INTRO (the film).

<!-- count -->
| System | What it is | Pieces | With a real name |
|---|---|---|---|
| The car | How the car moves: engine, gears, steering, grip on each surface, suspension, crashes and damage. | 292 | 292 |
| Tracks | The stages themselves: the road, the ground under the wheels, scenery, checkpoints, and loading them from the disc. | 127 | 127 |
| Race and timer | The race loop that runs 30 times a second, the stopwatch, split times, penalties, start and finish. | 352 | 352 |
| Other cars | The rival cars in arcade races and the ghost car. | 55 | 55 |
| Camera | Where the view sits and how it follows the car. | 102 | 102 |
| Race screen | What is drawn over the race: speed, gear, timer, co-driver arrows, map. | 51 | 51 |
| Menus | Every screen outside the race: car and stage choice, service area, options, results. | 669 | 669 |
| Saves | Reading and writing the memory card: championship progress, best times, settings. | 148 | 148 |
| Sound | Engine noise, effects, co-driver voice, music. | 91 | 91 |
| Drawing | Putting the 3D world on screen: models, textures, lighting, weather, dust, the hand-tuned drawing core. | 372 | 372 |
| Controller | Reading the pad, wheel and vibration. | 22 | 22 |
| Replays | Recording a run and playing it back. | 28 | 28 |
| Text | Fonts, drawing words, the languages. | 38 | 38 |
| Videos | Playing the intro and other film clips. | 6 | 6 |
| Disc and files | Finding and reading files from the CD, unpacking them. | 44 | 44 |
| Engine room | Start-up, memory, timing, the plumbing that holds the game together. | 55 | 55 |
| Maths | Small number helpers: angles, vectors, random numbers. | 39 | 39 |
| Sony's library | Ready-made code from Sony's PlayStation kit (drawing, sound, CD, pad, memory card). Not written by the game's team. | 305 | 236 |
| **Total** | | **2796** | **2727** |

2516 pieces were read one by one; the others are Sony's library, recognised by machine (signatures, or their place inside the library with no caller in the game's own code).
<!-- /count -->

Every piece the game's own team wrote has a real name. The pieces without one are the inner workings of Sony's library
(controller, disc, memory card, sound chip), which have no public name and nothing a mod would touch.

## How the game works

**The race**
- The race runs in steps, 30 a second (GAME/8006AFA0). Each step: read the pad, work out the forces on every car, move
  the cars, find where they are on the route, update the clock, prepare the picture. The clock is the step count; its
  last digit gets a small random nudge.
- A race is a table of phases (countdown, driving, finished, results, demo), each with an update and a drawing job.
- One piece decides everything after a stage: next player, restart, next stage, service area or menus (GAME/8006CFCC).
- Points: rally 12, 8, 6, 4, 2, 1 (SLUS/80024390); arcade 6, 4, 3, 2, 1, 0. Ties favour more wins, then the human.

**The car**
- Every car is one record with all its numbers: size, weight, engine pull, rev limit, six gears and reverse, how much
  of the power and braking goes to the front, steering, tyre. One piece fills them in for the 13 car models
  (GAME/8008C50C); the set-up screen changes seven of them (SLUS D_80050374).
- The physics step is GAME/800A2478: forces (8008BCEC), then movement (8008BB90). Distances are in metres. Speeds are
  kept in metres per 1/25 of a second and scaled to the 30 steps by one number, 0.833: the game looks first tuned
  for 25 steps a second. (The speedometer may then read about a fifth high: not checked on the running game.)
- Grip comes from tables: 48 kinds of ground, dry and wet, one grip before the wheel slides and a lower one while it
  slides, plus a bonus per tyre.
- Damage is real: hits land on a 3x3 grid of the car and become 34 worn parts. At worst the engine loses a quarter of
  its pull, the brakes a fifth, the steering wanders, gear changes slow down. In arcade it is only for show.
- Dents are stored as a list of up to 20 knocks and applied again to a clean body; mud is painted onto the car's
  paintwork dot by dot; lamps move with the dented metal.

**Stages, weather, light**
- A stage is two files (pictures, and everything else) and a grid of squares; only the squares in sight are drawn, at
  most 16 (12 on a split screen). The route is a list of points; some carry the timing marks and the drawing distance.
- Weather changes as you drive: each stage has a start and an end weather, and rain, wetness and sky slide from one to
  the other with the distance covered. The forecast in the service area is made to be sometimes wrong.
- Night starts at 21:00. The headlights are a routine that brightens the road within 24 metres of the car.
- Rain and snow are only 17 particles drawn several times. Only the first car leaves tyre marks and dust.

**Other cars**
- Arcade rivals are driven by small trained neural networks with hand-written rules on top (GAME/800E62C4, 800E5804),
  on a lighter physics until they are hit hard.
- Rally rivals do not drive at all: their order and times are made up before the stage from skill and luck
  (GAME/800CB69C). On the super special stage the opponent is a recording, held back to match its planned time.
- Replays and ghosts store button presses, not positions. Change the physics and old ones drive off the road.

**Menus**
- Every menu in the game (front end, pause, race end, service area) runs on one small engine in SLUS
  (80045E28 = one step of a page). A page is a fixed record: title, up to 21 lines, the page to go back to, and four
  jobs (open, every picture, draw, close). Five kinds of line: back, open a page, value, action, grid.
- All the pages are built once when the menus start (FRONTEND/8008C998), one small builder per page.
- The bars for engine and weight on the car screen come from a second copy of the numbers (FRONTEND/8006E46C).

**Saves**
- The game has its own memory card layer over Sony's (SLUS/8003EDB4 writes, 8003F210 reads). All card screens are one
  conversation of numbered steps (FRONTEND/8005EF24).
- Three kinds of file: settings, one file per driver profile, and a championship file with four saved games. A
  profile's file name is the driver's identity (initials, birthday, two random numbers).
- Files are checked by a mark, a size and two random keys, not by their contents: an edited save is still accepted.

**Service area**
- Service time is a purse of 60 minutes per player (SETUP/80066FB0). Each of the 11 repairs and 7 set-up changes
  takes time from it; undoing gives the time back. Everything is done on copies until you leave for the stage.

**Sound**
- The engine is a mix of recordings with separate curves for low revs, on and off the throttle (GAME/800C0920).
- Music is one disc file with several tracks woven together (SLUS/80039A94): menus use track 8, service area 10.
- Each stage loads one sound file for its ground; changing ground is a half-second blend.

**Drawing**
- The core that draws the road is hand-written and rewrites its own instructions to change settings.
- Near triangles are cut in four again and again so the road pictures do not bend; fog is 256 ready steps.
- Split screen trades distance for speed: wider view, drawing stops at 80 metres, less scenery.

**Cheats and secrets**
- 8 bonus cheats and 15 secret names, typed as a driver's long name (FRONTEND/800822D4). Cheat 2 is a mirror mode,
  cheat 0 makes the handbrake fire shots, cheat 5 is a turbo, another gives big wheels.
- After 30 minutes of racing in total the main menu gains an extra line (the credits).

## What to mod first
1. **Car numbers**: weight, engine, rev limit, size, per model: GAME/8008C50C. Plain numbers in one piece. Change the
   menu's copy too (FRONTEND/8006E46C) or the bars will not move.
2. **Service time**: one number, 360000 hundredths = 60 minutes (SETUP/80066FB0); repair and set-up costs are two
   small tables (SETUP D_80075CDC, D_80075D0C).
3. **Points and records to beat**: SLUS/80024390 (points), SLUS/8001C5A8 (starting records: 8:00 a stage).
4. **Cameras**: chase camera limits (height 1.2-2.0, distance 5-10: GAME/80066A58), trackside camera table
   (GAME D_800DAEC4).
5. **How far you see**: squares drawn (16, SLUS/800335F8), fog start and distance (SLUS D_80049D44, D_80049D48),
   headlight reach (24 metres, GAME 0x800E5104). The engine stops drawing scenery when its memory runs short, so a
   longer view loses scenery before it crashes.
6. **Grip and rivals**: grip tables per ground and tyre (GAME D_800D7EE8, D_800D8044, D_800D81C4); Expert rivals'
   grip bonus (GAME/800EAD04); rally rivals' times (three tables by difficulty, GAME/800CB580).
7. **Films at power-on**: their lengths and the first skippable picture are numbers in BOOT/8005B648.
8. **A new menu line**: call one of the five line adders between "start page" and "finish page" (SLUS/80046734 ...
   800470FC). Never more than 21 lines: nothing checks it and the 22nd overwrites the page's own jobs.
Harder: true 60 steps a second. The car forces are scaled by a step length that looks made for it (GAME/8008DEAC), but
the clock, replays, effects and rival driving all count steps.

## Odd things found in the original (read in the code, not tried)
- The bonus car for "all trophies" asks for all second places: one first place makes it fail (SLUS/8001EFEC).
- Weather along the stage may blend to 96% instead of 80% (GAME/800D30A8).
- The picture-memory clear uses x instead of y for the bottom edge (SLUS/80034B7C).
- A new save file is written with 8 KB starting at a 512-byte header, so leftover memory goes onto the card
  (SLUS/8003EDB4).
- The service-area pointer lines are stored once for all players, so with two different cars one set may miss.

## Not checked yet
- Everything here comes from reading the code, not from changing the running game.
- Seven routines were never cut out as pieces of their own (six of them are outside the count of 2,713): the headlight routine (GAME
  0x800E5104, 346 instructions), the intro program (INTRO 0x8005AE98), the controller calibration page (FRONTEND
  0x8005BA3C) and four small ones. They are read and named in `data.tsv` (search "never split"), not yet rebuilt as C.
- A few pieces are two routines glued together or sharing one ending.
