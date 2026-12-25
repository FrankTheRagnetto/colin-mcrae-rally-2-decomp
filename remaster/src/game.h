/* game.h — the pieces of the game our code calls. The name IS the address (tools/compila.py links func_/D_ + 8 hex
 * digits to it); what each one is: decomp/names.tsv and decomp/data.tsv, at the top of this repo. */
#pragma once
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s32 p0; s16 w, h; u8 p8[0x30]; u8 list[4]; } Screen;
typedef struct { u8 name[4]; u32 car : 6, automatic : 1, time : 16, rest : 9; } GameRec;   /* the game's own track record */
typedef struct { u8 p[0x1210]; GameRec lap[8]; } GameRecs;
typedef struct { u32 car : 6, automatic : 1, set : 1, rest : 24; u32 time; } OwnRec;       /* a driver's own best lap */
typedef struct { u8 p[0x4BC]; OwnRec lap[8]; } OwnRecs;
typedef struct { u8 p[0x10]; u8 name[4]; u8 q[0x6C]; OwnRecs book; u8 r[0x64C - 0x80 - sizeof(OwnRecs)]; } Profile;
typedef struct { s32 players, f4, f8, race, f10, group; } Now;

extern Screen *D_80049A00;
extern Now D_80050584;                       /* what is being raced */
extern Profile D_8004E354[4];                /* the drivers in memory */
extern u8 D_80054B6C[];                      /* the game's shared text buffer */

GameRecs *func_8001CB90(void);               /* all the records */
OwnRecs *func_8001EF68(s32 driver);
u32 *func_8001EF04(s32 driver);              /* latest results: [8] = lap time */
u8 *func_8001E2B4(u8 driver);                /* the three letters */
s32 func_8001EA1C(u8 driver);                /* car */
s32 func_8001EA9C(u8 driver);                /* automatic gearbox */
void func_8001CB9C(void);                    /* records changed: save the settings file on the way to the menus */
s32 func_800264A0(void *to, const void *format, ...);
u8 *func_80034044(s32 id);                   /* a text of the game, in the player's language */
void func_80019DF0(s32 font, const void *text, s16 x, s16 y, const void *colour, s32 align);
void func_80036394(void *list, const Rect *r, const void *colour, s32 see_through);
