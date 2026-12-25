/* gfx_begin_race_view - At the start of drawing one player's view in a race, loads that view's camera placement into the 3D hardware and, with rivals on the road, picks which cars get their full model. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8004C5B8;
extern M2C_UNK D_80056EA8;

void gfx_begin_race_view(s32 arg0, s32 arg1, s32 arg2, M2C_UNK arg3) {
    if (sys_get_program() == 4) {
        math_combine_transforms(&D_8004C5B8, &D_80056EA8, arg2);
        gfx_load_object_transform(&D_8004C5B8);
        if (race_has_rival_cars() != 0) {
            func_800F35D4(arg3, arg2 + 0x84);
        }
    }
}
