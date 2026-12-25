/* race_get_player_car - Tells which car model a given player has chosen. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[8]; u8 unk8; u8 pad9[0xBB]; } StageA;
typedef struct { u32 unk0; u8 pad4[0x2C]; } StageB;
extern StageA D_8004DA28[];
extern StageB D_8004E050[];
u8 race_get_game_mode(void);

s32 race_get_player_car(u8 arg0) {
    if (race_get_game_mode() == 4) {
        return D_8004DA28[arg0].unk8;
    }
    return D_8004E050[arg0].unk0 & 0x3F;
}
