/* car_get_wheel_speed - Turns the spinning speed of one wheel into a road speed, in miles or kilometres per hour. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 pad[0x814]; s32 t[4]; } T;
s32 car_get_wheel_speed(T *arg0, u8 arg1, s32 arg2) {
    s32 r;

    r = math_mul_fixed(arg0->t[arg1], 0x4000);
    switch (arg2) {
    case 0:
        r = math_mul_fixed(r, 0x431168);
        break;
    case 1:
        r = math_mul_fixed(r, 0x6BFA9F);
        break;
    }
    return r;
}
