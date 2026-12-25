/* car_update_engine_revs - Sets the engine speed for this tick: from the wheels when in gear, from the throttle in neutral, with a scripted rev-up when one is asked for, and never above the engine's limit. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct {
    u8 p0[0x1B5]; u8 f1B5;
    u8 p1[0x734 - 0x1B6]; s32 f734; u8 p2[0x10]; s32 max; s32 f74C; s32 f750; s32 f754; s32 rpm; s32 f75C, f760; s32 over; s32 clutch; s32 f76C;
    s32 ratio[8]; u8 p3[0x814 - 0x790]; s32 wheel[4];
    u8 p4[0xA9A - 0x824]; s16 timer; u8 p5[0xABE - 0xA9C]; s8 gear; u8 p6[0xAEC - 0xABF]; u8 fAEC; u8 p7[10]; u8 limit; u8 p8[2]; u8 fAFA;
} Car;
extern s16 D_80013140[];
extern s32 D_800D6EC0;
extern Car *D_800DB1CC;
s32 math_mul_fixed(s32, s32);

void car_update_engine_revs(void) {
    s32 a, b, d;
    s16 ang;

    if (D_800DB1CC->gear != 0 && D_800DB1CC->fAFA == 0) {
        a = math_mul_fixed(D_800DB1CC->wheel[0], D_800DB1CC->ratio[D_800DB1CC->gear]);
        a += math_mul_fixed(D_800DB1CC->wheel[1], D_800DB1CC->ratio[D_800DB1CC->gear]);
        if (D_800DB1CC->f1B5 != 0 && D_800DB1CC->clutch != 0) {
            b = a;
        } else {
            b = math_mul_fixed(D_800DB1CC->wheel[2], D_800DB1CC->ratio[D_800DB1CC->gear]);
            b += math_mul_fixed(D_800DB1CC->wheel[3], D_800DB1CC->ratio[D_800DB1CC->gear]);
        }
        a /= 2;
        b /= 2;
        D_800DB1CC->rpm += math_mul_fixed(b + math_mul_fixed(a - b, D_800DB1CC->clutch) - D_800DB1CC->rpm, 0x10000);
    } else if (D_800DB1CC->fAEC == 0 && D_800DB1CC->timer == 0) {
        D_800DB1CC->rpm += math_mul_fixed(D_800DB1CC->f734, 0xA0000);
    } else if (D_800DB1CC->fAEC != 0) {
        if (D_800DB1CC->timer > 1000) {
            D_800DB1CC->timer -= math_mul_fixed(D_800D6EC0, 0x3E80000) >> 16;
            if (D_800DB1CC->timer < 0) {
                D_800DB1CC->timer = 0;
            }
        } else {
            D_800DB1CC->fAEC = 0;
            D_800DB1CC->timer = 25000;
        }
    } else if (D_800DB1CC->timer > 0) {
        d = math_mul_fixed(0x190000 - math_mul_fixed(0x41, D_800DB1CC->timer << 16), 0xA3D);
        ang = math_mul_fixed(d, 0x8C0000) / 360 >> 4;
        D_800DB1CC->rpm = math_mul_fixed(math_mul_fixed(D_80013140[ang & 0xFFF] * 4, 0x10000), D_800DB1CC->max);
        D_800DB1CC->timer -= math_mul_fixed(D_800D6EC0, 0x3E80000) >> 16;
        if (D_800DB1CC->timer < 0) {
            D_800DB1CC->timer = 0;
        }
        if (ang < 0x400) {
            D_800DB1CC->f750 = 0x10000;
        }
    }
    if (D_800DB1CC->rpm < 0) {
        D_800DB1CC->rpm = 0;
        D_800DB1CC->limit = 0;
    } else if (D_800DB1CC->rpm > D_800DB1CC->max) {
        d = D_800DB1CC->rpm - D_800DB1CC->max;
        if (d > 0xCCCC) {
            d = math_mul_fixed(d - 0xCCCC, 0x10000);
            if (d > 0x10000) {
                d = 0x10000;
            }
            D_800DB1CC->over = math_mul_fixed(d, 0x51EB);
            D_800DB1CC->limit = 1;
        } else {
            D_800DB1CC->limit = 0;
        }
        D_800DB1CC->rpm = D_800DB1CC->max;
    } else {
        D_800DB1CC->limit = 0;
    }
}
