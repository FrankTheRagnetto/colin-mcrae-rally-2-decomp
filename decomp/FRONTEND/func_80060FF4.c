/* race_set_game_mode - Stores which kind of game was chosen: rally, time trial, knock-out challenge or one of the arcade modes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 unk0[5]; u32 unk14_0 : 3; u32 unk14_3 : 7; u32 unk14_10 : 22; } Unk8004C64C;
extern Unk8004C64C D_8004C64C;

void race_set_game_mode(s32 arg0) {
    D_8004C64C.unk14_3 = arg0;
}
