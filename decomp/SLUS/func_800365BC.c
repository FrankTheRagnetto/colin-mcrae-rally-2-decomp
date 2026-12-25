/* gfx_reset_picture_list - Clean-up job: forgets all the loaded pictures' records, so that the next part of the game can fill the list again from the start. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80049EFC;

s32 gfx_reset_picture_list(void) {
    D_80049EFC = 0;
    return 1;
}
