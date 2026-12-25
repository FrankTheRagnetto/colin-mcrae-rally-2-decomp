/* car_get_random_pick_model - Turns a number from 0 to 5 into a car model, using a short fixed list; the knock-out challenge uses it to draw its car at random. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800491B4;

s32 car_get_random_pick_model(s32 arg0) {
    return *((__typeof__(D_800491B4) *)((char *)(__typeof__(D_800491B4) *)((char *)&D_800491B4 + (arg0 * 4))));
}
