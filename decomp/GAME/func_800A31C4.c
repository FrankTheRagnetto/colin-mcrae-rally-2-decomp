/* car_stub_setup_leftover - Hands the number 100 to a routine that does nothing and stores the number 6 in a place no other race piece reads. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D7068;

void car_stub_setup_leftover(void) {
    car_stub_setup_number(100.0);
    D_800D7068 = 6;
}
