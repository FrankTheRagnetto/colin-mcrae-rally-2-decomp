/* gfx_update_race_textures - Between two race pictures, refreshes images in video memory: mud spots on the car, lamp colours, and checks whether the sun is in sight. Skipped while a part of the game is loading. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void gfx_update_race_textures(void) {
    if ((sys_is_loading_program_part() == 0) && (sys_get_program() == 4)) {
        func_800609C4(0);
        func_8005DB40(0);
        func_8005DF58(0);
        func_8005D64C();
    }
}
