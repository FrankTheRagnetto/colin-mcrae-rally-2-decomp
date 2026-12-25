/* car_steer_digital - Turns the front wheels for plain buttons: steering builds up while a direction is held, recentres when released, and the wheels move at most about 3 to 6 degrees per tick. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct {
    u8 p0[0x74]; s32 f74; u8 p1[0x20]; s32 f98; u8 p2[0x1B0 - 0x9C]; u8 gas, brake;
    u8 p3[0x7B8 - 0x1B2]; s32 f7B8; u8 p4[0x14]; s32 v; s32 f7D4;
    u8 p5[0xAB0 - 0x7D8]; s16 cur, want;
} Car;
extern Car *D_800DB580;
extern s32 D_800DB588;
extern s32 D_800DB58C;
extern s32 D_800DB590;
void car_compute_steering_lock(void);
void car_compute_digital_steer_step(void);
s32 math_mul_fixed(s32, s32);

void car_steer_digital(void) {
    s32 k, t, lo, a;
    s16 d, step; s32 e = 0, f = 0;

    car_compute_steering_lock();
    car_compute_digital_steer_step();
    D_800DB590 = D_800DB580->f7D4;
    if (D_800DB580->v == 0) {
        D_800DB590 = 0;
    } else if (math_mul_fixed(D_800DB588, D_800DB580->v) > 0) {
        D_800DB590 = -D_800DB590;
    }
    k = math_mul_fixed(D_800DB580->f74 + D_800DB580->f98, 0x8000);
    k = 0x10000 - k;
    D_800DB58C = math_mul_fixed(D_800DB58C, k);
    D_800DB590 = math_mul_fixed(D_800DB590, k);
    D_800DB58C = math_mul_fixed(D_800DB58C, D_800DB580->f7B8);
    D_800DB590 = math_mul_fixed(D_800DB590, D_800DB580->f7B8);
    if ((D_800DB580->gas == 0 && D_800DB580->brake == 0) || (D_800DB580->gas != 0 && D_800DB590 > 0) || (D_800DB580->brake != 0 && D_800DB590 < 0)) {
        t = D_800DB590 + D_800DB58C;
        a = __builtin_abs(D_800DB580->v);
        if (t >= 0 ? a <= t : a <= -t) {
            D_800DB580->v = 0;
        } else {
            D_800DB580->v += t;
        }
    } else if (D_800DB580->brake != 0) {
        lo = math_mul_fixed(0, k);
        D_800DB580->v += D_800DB58C;
        if (D_800DB580->v < -0x10000) {
            D_800DB580->v = -0x10000;
        } else if (D_800DB580->v > -lo) {
            D_800DB580->v = -lo;
        }
    } else if (D_800DB580->gas != 0) {
        lo = math_mul_fixed(0, k);
        D_800DB580->v += D_800DB58C;
        if (D_800DB580->v > 0x10000) {
            D_800DB580->v = 0x10000;
        } else if (D_800DB580->v < lo) {
            D_800DB580->v = lo;
        }
    }
    D_800DB580->want = -(math_mul_fixed(D_800DB588, D_800DB580->v) / 360 >> 4);
    d = D_800DB580->want - D_800DB580->cur;
    step = math_mul_fixed(0x22, 0x10000 - k) + 0x22;
    f = step;
    if (d >= 0 ? d < step : -d < step) {
        D_800DB580->cur = D_800DB580->want;
    } else if (d > 0) {
        D_800DB580->cur += step;
    } else {
        D_800DB580->cur -= step;
    }
}
