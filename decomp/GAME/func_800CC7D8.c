/* race_get_player_stage_position - Gives a player's place in the standings at the finish of the stage. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 a; s8 idx[0xB0]; s8 t[8][16]; } S;
extern S D_800E26EC;
s32 race_get_final_split_number(void);

s32 race_get_player_stage_position(s32 arg0) {
    s32 i = D_800E26EC.idx[arg0];
    return D_800E26EC.t[race_get_final_split_number()][i];
}
