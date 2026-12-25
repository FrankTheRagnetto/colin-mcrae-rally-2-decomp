/* menu_get_arcade_lap_code - Hands over the number code of the best time on one arcade track, so the arcade times screen can print it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800A5520;

void *menu_get_arcade_lap_code(s32 arg0) {
    return (__typeof__(D_800A5520) *)((char *)(__typeof__(D_800A5520) *)((char *)&D_800A5520 + (arg0 * 0x19)));
}
