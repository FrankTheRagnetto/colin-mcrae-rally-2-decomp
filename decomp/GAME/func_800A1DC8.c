/* car_spin_wheels - Turns each car's wheels round by how fast they are spinning, and leaves them still when the car is parked and no pedal or handbrake is pressed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 pad[0xB5]; u8 fB5; } Sub;
typedef struct {
    u8 p0[0x1B0]; s32 f1B0; u8 f1B4, f1B5; u8 p1[0x6E0 - 0x1B6];
    Sub *f6E0; u8 p2[0x814 - 0x6E4];
    s32 f814[4]; u8 p3[0xAF1 - 0x824];
    u8 fAF1; u8 p4[0xB1E - 0xAF2];
    u8 fB1E, fB1F;
} Car;
extern s32 D_800D6EC0;
extern Car *D_800D7064;
extern u16 D_800DE580[][4];
extern u8 D_800DE5B0[][4];
extern s16 D_800DE82C[];
extern s16 D_800DE868;

void car_spin_wheels(void) {
    s32 k, i, n, v;
    Car *c;

    k = D_800DE868;
    while (--k >= 0) {
        n = D_800DE82C[k];
        c = &D_800D7064[n];
        if (c->fB1E == 0 && c->f6E0->fB5 != 0) {
            for (i = 0; i < 4; i++) {
                v = c->f814[i];
                v = math_mul_fixed(v, D_800D6EC0);
                if (c->fAF1 == 0 || (c->f1B0 & 0xFFFF0000) || c->f1B5 != 0) {
                    D_800DE580[n][i] -= math_mul_fixed(v, 0x28B);
                }
                if (i == 0 || i == 2) {
                    if (__builtin_abs(v) > 0x8000) {
                        D_800DE5B0[n][i] = 1;
                    } else {
                        D_800DE5B0[n][i] = 0;
                    }
                } else {
                    if (__builtin_abs(v) > 0x8000) {
                        D_800DE5B0[n][i] = 0;
                    } else {
                        D_800DE5B0[n][i] = 1;
                    }
                }
            }
        }
    }
}
