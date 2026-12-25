/* save_set_default_settings - Wipes the options and records and fills in the factory values: all volumes at 100, one player, screen position, the custom camera and empty controller set-ups for two pads. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct {
    s32 id;
    u32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 26;
    s32 x[4];
    s32 y[4];
    s32 z[4];
    s16 w[7];
} Pl;
typedef struct {
    s32 p0[4];
    s32 f10;
    u32 a0 : 3, a3 : 7, a10 : 3, a13 : 4, a17 : 1, a18 : 1, a19 : 1, a20 : 3, a23 : 4, a27 : 4, a31 : 1;
    u32 c0 : 7, c7 : 7, c14 : 7, c21 : 1, c22 : 2, c24 : 2, c26 : 1, c27 : 1, c28 : 1, c29 : 1, c30 : 1, c31 : 1;
    u32 d0 : 1, d1 : 5, d6 : 3, d9 : 1, d10 : 4, d14 : 4, d18 : 14;
    s32 p20;
    u8 f24, f25;
    s32 f28, f2C, f30;
    s16 f34;
    s32 f38;
    Pl pl[2];
    u8 p1[0xCC - 0xCC];
    u32 e0 : 2, e2 : 2, e4 : 2, e6 : 2, e8 : 4, e12 : 4, e16 : 4, e20 : 2, e22 : 10;
    s32 pD0;
    u8 fD4[0x13A8 - 0xD4];
} Cfg;
extern Cfg D_8004C64C;
void sys_fill_memory(Cfg *, s32, s32);
void save_reset_records(u8 *);

void save_set_default_settings(void) {
    s32 i, j;

    sys_fill_memory(&D_8004C64C, 0, 0x13A8);
    D_8004C64C.f10 = 10;
    D_8004C64C.f24 = 12;
    D_8004C64C.f25 = 4;
    D_8004C64C.f34 = 45;
    D_8004C64C.f30 = 0xE0000;
    D_8004C64C.f38 = 4;
    D_8004C64C.e8 = 1;
    D_8004C64C.e12 = 1;
    D_8004C64C.e16 = 1;
    D_8004C64C.e2 = 1;
    D_8004C64C.e4 = 1;
    D_8004C64C.e6 = 1;
    D_8004C64C.e20 = 0;
    D_8004C64C.a10 = 1;
    D_8004C64C.a13 = 1;
    D_8004C64C.a18 = 1;
    D_8004C64C.c24 = 0;
    D_8004C64C.c26 = 1;
    D_8004C64C.c27 = 1;
    D_8004C64C.c28 = 1;
    D_8004C64C.c29 = 1;
    D_8004C64C.a19 = 0;
    D_8004C64C.d1 = 3;
    D_8004C64C.d14 = 3;
    D_8004C64C.d10 = 3;
    D_8004C64C.d6 = 5;
    D_8004C64C.c31 = 1;
    D_8004C64C.a23 = 0;
    D_8004C64C.a27 = 0;
    D_8004C64C.f28 = 0x18000;
    D_8004C64C.f2C = 0x68000;
    D_8004C64C.c0 = 100;
    D_8004C64C.c7 = 100;
    D_8004C64C.c14 = 100;
    D_8004C64C.c21 = 1;
    D_8004C64C.c30 = 1;
    save_reset_records(D_8004C64C.fD4);
    D_8004C64C.a31 = 0;
    D_8004C64C.a0 = 6;
    for (i = 0; i < 2; i++) {
        D_8004C64C.pl[i].id = -1;
        D_8004C64C.pl[i].b0 = 0;
        D_8004C64C.pl[i].b1 = 0;
        D_8004C64C.pl[i].b2 = 0;
        D_8004C64C.pl[i].b3 = 1;
        D_8004C64C.pl[i].b4 = 0;
        D_8004C64C.pl[i].b5 = 0;
        for (j = 0; j < 4; j++) {
            D_8004C64C.pl[i].x[j] = 0;
            D_8004C64C.pl[i].y[j] = -0x10000;
            D_8004C64C.pl[i].z[j] = 0x10000;
        }
        for (j = 0; j < 7; j++) {
            D_8004C64C.pl[i].w[j] = 0;
        }
    }
}
