/* sys_is_loading_program_part - Tells whether the game is in the middle of loading another part of its program. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_80049100;

u8 sys_is_loading_program_part(void) {
    return D_80049100;
}
