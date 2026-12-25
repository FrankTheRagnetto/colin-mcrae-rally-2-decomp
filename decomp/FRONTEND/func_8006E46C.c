/* menu_get_car_ratings - Gives the figures shown for a car on the choice screen: engine strength and weight as bars out of 11, and which wheels are driven. A car it does not know gets random figures. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

s32 rand(void);

void menu_get_car_ratings(u32 arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    s32 n = 0x400;
    s32 a, b, c;

    switch (arg0) {
    case 6:
        a = 0x63D7;
        b = 0x3A6;
        c = 0;
        break;
    case 7:
        a = 0x4A3D;
        b = 0x3C7;
        c = 2;
        break;
    case 2:
        a = 0x5687;
        b = 0x3E8;
        c = 0;
        break;
    case 1:
        a = 0x570A;
        b = 0x400;
        c = 0;
        break;
    case 8:
        a = 0x3AE1;
        b = 0x1BF;
        c = 1;
        break;
    case 5:
        a = 0x5C28;
        b = 0x3E8;
        c = 0;
        break;
    case 0:
    case 3:
    case 4:
        a = 0x570A;
        b = 0x3E8;
        c = 0;
        break;
    case 9:
        a = 0x6666;
        b = 0x345;
        c = 0;
        break;
    case 11:
        a = 0x75C2;
        b = 0x2FC;
        c = 0;
        break;
    case 10:
        a = 0x570A;
        b = 0x2DC;
        c = 2;
        break;
    case 12:
        a = 0x570A;
        b = 0x34E;
        c = 0;
        break;
    default:
        a = rand() % 65535;
        b = rand() % 1000;
        c = rand() % 3;
        break;
    }
    *arg1 = math_mul_fixed(math_div_fixed(a, 0x75C2), 0xB0000) >> 0x10;
    *arg2 = b * 0xB / n;
    *arg3 = c;
}
