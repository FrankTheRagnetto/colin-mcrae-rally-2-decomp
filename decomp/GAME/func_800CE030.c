/* trk_get_car_route_record - Gives the record that says where a car is along the route. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800E2C00;

void *trk_get_car_route_record(s32 arg0) {
    return (__typeof__(D_800E2C00) *)((char *)(__typeof__(D_800E2C00) *)((char *)&D_800E2C00 + (arg0 * 0x18)));
}
