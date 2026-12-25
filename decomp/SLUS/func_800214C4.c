/* car_get_arcade_slot_car - Tells which car was picked for each of the six places in an arcade race. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8004FE0C;

s32 car_get_arcade_slot_car(s32 arg0) {
    return *((__typeof__(D_8004FE0C) *)((char *)&D_8004FE0C + (arg0 * 4)));
}
