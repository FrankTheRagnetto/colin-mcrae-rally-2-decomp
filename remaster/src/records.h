/* records.h — the best lap of every car on every arcade track: 8 tracks x 21 cars. */
#pragma once
#include "game.h"
#define MAGIC 0x52414333                     /* "3CAR" */
#define TRACKS 8
#define CARS 21
#define NO_TIME 24000                        /* the game's starting record, 4:00.00: nobody drove it */
typedef struct { u8 name[3]; u8 automatic; u16 time; } CarRec;      /* time in hundredths, 0 = none */
#define DRIVERS 18
typedef struct { u8 name[4]; u16 car[CARS], track[TRACKS]; } Laps;   /* laps driven, counted since this version */
/* yellow: this driver's Panda, in the order of NAMES (src/skins.h). */
/* A day is year since 2000 << 9 | month << 5 | day; 0 = not known. The console has no clock: whoever starts the game
 * writes `today` in the last 4 bytes, in the save file (block of the settings file, +0x1FFC) or in memory (0x801FFEFC):
 * the day, then the same 16 bits turned over. It never stays in the save file: a day left there would be a wrong one. */
typedef struct { u32 magic, sum; CarRec r[TRACKS][CARS]; u16 day[TRACKS][CARS]; Laps laps[DRIVERS]; u8 yellow[DRIVERS]; u8 pad[70]; u32 today; } CarRecs;   /* 0xA00 bytes, as in the save file */
#define RECS ((CarRecs *)0x801FF500)         /* the last 2.5 KB of what was the game's working memory */

void rec_sync(void);
s32 offer(s32 track, u32 car, u32 time, const u8 *name, s32 automatic, u32 day);     /* 1 = a new record of that car */
u32 today(u32 stamp);                        /* the day, or 0 if it is not one */
extern u8 rec_new[4];                        /* this player's last lap was a car record */
