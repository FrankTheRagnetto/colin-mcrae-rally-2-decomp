/* race_get_current_lap_time - Gives the time since a car last crossed the line, stopping at 59:59.99. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 pad[0x7C]; s32 t; u8 pad80[8]; } T;
extern s32 D_800DA3DC;
extern T D_800E9358[];

s32 race_get_current_lap_time(s32 arg0) {
    s32 v = D_800DA3DC - D_800E9358[arg0].t;

    if (v <= 0x57E3F) {
        return v;
    }
    return 0x57E3F;
}
