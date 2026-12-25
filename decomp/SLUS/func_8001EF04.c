/* race_get_player_results - Finds the block holding a player's latest results (stage time, rally result, championship result, best lap); nothing if the player has no profile. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u32 a:18, id:4, c:10; u32 p[11]; } R;
typedef struct { u8 p[0x64C]; } Car;
typedef struct { u32 f; u32 p[11]; } R2;
extern R D_8004E050[];
extern Car D_8004E3B0[];
Car *race_get_player_results(s32 arg0) {
    s32 i = D_8004E050[arg0].id;
    if (i != 0xF) return &D_8004E3B0[i];
    return NULL;
}
