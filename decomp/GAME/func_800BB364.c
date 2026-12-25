/* gfx_set_effects_ready_flag - Switches on a flag when the race's visual effects are set up; nothing in the code we have ever looks at that flag. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800E1908;

void gfx_set_effects_ready_flag(void) {
    D_800E1908 = 1;
}
