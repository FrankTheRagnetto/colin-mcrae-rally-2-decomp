/* menu_is_part_repaired - Tells whether a player has already chosen to repair a given part during this service. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_80078C44[][12];

u8 menu_is_part_repaired(s32 arg0, s32 arg1) {
    return D_80078C44[arg0][arg1];
}
