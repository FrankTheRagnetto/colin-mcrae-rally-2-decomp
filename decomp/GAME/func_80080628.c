/* car_get_start_rotation - Gives the direction the cars face at the start of the stage, the same for every car. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800DAF48;

s32 car_get_start_rotation(void) {
    return D_800DAF48;
}
