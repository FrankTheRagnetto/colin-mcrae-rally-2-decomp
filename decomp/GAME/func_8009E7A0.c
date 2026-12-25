/* car_are_cars_touching - Says whether two cars are touching each other at this moment; in head-to-head races, touching while almost level can end the run of one of them. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800DE39C;

u8 car_are_cars_touching(void) {
    return D_800DE39C;
}
