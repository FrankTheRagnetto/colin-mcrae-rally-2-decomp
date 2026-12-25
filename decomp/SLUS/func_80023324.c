/* race_store_arcade_result - Writes a player's final result for an arcade series into the latest results: place, points and total time. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u32 a:3, b:2, c:6, d:21; s32 v; } F;
typedef struct { u8 p0[0x18]; F f; } S;
S *race_get_player_results(s32);

void race_store_arcade_result(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    F *f = &race_get_player_results(arg0)->f;
    if (f != NULL) {
        f->v = arg3;
        f->c = arg2;
        f->a = arg1;
        f->b = arg1;
        if (f->b >= 4) f->b = 0;
    }
}
