/* race_save_setup_before_demo - Remembers the chosen kind of game, difficulty, players, rally, stage, laps and rivals before the self-playing demo replaces them. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
extern s32 D_8004C648, D_8004D9F4, D_8004D9F8, D_8004D9FC, D_8004DA00, D_8004DA04, D_8004DA08, D_8004DA0C, D_8004DA10, D_8004DA18, D_8004DA1C;
typedef struct { u8 pad[0x14]; u32 b0:3, b3:7, b10:3, b13:4, b17:6, b23:4, b27:4, b31:1; } S;
extern S D_8004C64C;
void race_save_setup_before_demo(void) {
    D_8004C648 = D_8004C64C.b3;
    D_8004DA04 = D_8004C64C.b13;
    D_8004D9FC = D_8004C64C.b10;
    D_8004DA10 = (u8)race_get_rival_count();
    D_8004D9F4 = (u8)race_get_arcade_level();
    D_8004D9F8 = (u8)race_get_arcade_race();
    D_8004DA08 = (u8)race_get_lap_count();
    D_8004DA00 = (u8)track_get_stage();
    D_8004DA0C = (u8)track_get_rally();
    D_8004DA18 = D_8004C64C.b23;
    D_8004DA1C = D_8004C64C.b27;
}
