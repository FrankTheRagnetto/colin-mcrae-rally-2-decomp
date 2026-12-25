/* menu_start_car_turn - Starts turning the car in the service area to a new angle, trying to take the shorter way round; the turn lasts a fifth of a second. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s16 x, y, z, w; } SV;
typedef struct { s32 x, y, z; } V3;
extern u8 D_80075D3C[];
extern SV D_800791B0[];
extern SV D_800791D0[];
extern SV D_800791F0[];
extern SV D_80079210[];
extern s32 D_80079230[];
extern s32 D_80079240;
s32 sys_get_clock_hundredths(void);

void menu_start_car_turn(s32 arg0, SV *arg1) {
    V3 d;
    s32 v;

    v = sys_get_clock_hundredths();
    D_80079240 = 0x14;
    D_80079230[arg0] = v;
    D_80075D3C[arg0] = 1;
    D_800791D0[arg0].x = D_800791F0[arg0].x;
    D_800791D0[arg0].y = D_800791F0[arg0].y;
    D_800791D0[arg0].z = D_800791F0[arg0].z;
    D_800791B0[arg0].x = arg1->x;
    D_800791B0[arg0].y = arg1->y;
    D_800791B0[arg0].z = arg1->z;
    d.x = (D_800791B0[arg0].x * 360 << 4) - (D_800791D0[arg0].x * 360 << 4);
    d.y = (D_800791B0[arg0].y * 360 << 4) - (D_800791D0[arg0].y * 360 << 4);
    d.z = (D_800791B0[arg0].z * 360 << 4) - (D_800791D0[arg0].z * 360 << 4);
    if (__builtin_abs(d.x) > 0xB40000) {
        if (d.x > 0) {
            d.x = 0x1680000 - d.x;
        } else {
            d.x = d.x + 0x1680000;
        }
    }
    if (__builtin_abs(d.y) > 0xB40000) {
        if (d.y > 0) {
            d.y = 0x1680000 - d.y;
        } else {
            d.y = d.y + 0x1680000;
        }
    }
    if (__builtin_abs(d.z) > 0xB40000) {
        if (d.z > 0) {
            d.z = 0x1680000 - d.z;
        } else {
            d.z = d.z + 0x1680000;
        }
    }
    D_80079210[arg0].x = (d.x / 360) >> 4;
    D_80079210[arg0].y = (d.y / 360) >> 4;
    D_80079210[arg0].z = (d.z / 360) >> 4;
}
