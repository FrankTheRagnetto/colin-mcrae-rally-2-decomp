/* menu_get_setup_line_setting - Tells which car setting a line of the set-up list stands for. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80077C64;

s32 menu_get_setup_line_setting(s32 arg0) {
    return *((__typeof__(D_80077C64) *)((char *)(__typeof__(D_80077C64) *)((char *)&D_80077C64 + (arg0 * 4))));
}
