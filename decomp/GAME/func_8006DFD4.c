/* race_get_paused_blend - Gives the in-between-steps value used to place the camera and work out screen fades while the game is paused; no piece was found that ever sets it. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800DA2B8;

s32 race_get_paused_blend(void) {
    return D_800DA2B8;
}
