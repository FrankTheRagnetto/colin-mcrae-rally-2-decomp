/* car_apply_rough_ground - Shakes a car on rough or soft ground: each wheel gets a bump of up to 0.4 units, bigger with speed, and the car loses 3% of its speed every tick. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V3;
typedef struct {
    u8 p0[0x244]; V3 f244[4]; u8 p1[0x3C4 - 0x274];
    V3 f3C4; u8 p2[0x520 - 0x3D0];
    V3 f520[4]; u8 p3[0x72C - 0x550];
    s32 f72C; u8 p4[0x8B0 - 0x730];
    s32 f8B0[4]; u8 p5[0xB08 - 0x8C0];
    u8 fB08[4];
} Car;
typedef struct { u8 p[0x520]; V3 v; } Off;
extern Car *D_800DA5B8;
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define AB2(x) ((x) >= 0 ? (x) : -(x))
#define AB3(x) ((x) > 0 ? (x) : -(x))
#define MIN(a, b) ((a) > (b) ? (b) : (a))

void car_apply_rough_ground(Car *arg0) {
    s32 i, k, d, v;
    V3 *p;

    D_800DA5B8 = arg0;
    for (i = 0; i < 4; i++) {
        k = D_800DA5B8->f72C;
        if (k > 0x10000) {
            k = 0x10000;
        }
        k = math_mul_fixed(k, 0x6666);
        d = ABS(ABS(D_800DA5B8->f244[i].x) - ABS(D_800DA5B8->f244[i].z));
        d %= 1025;
        v = math_mul_fixed(d << 6, k);
        if (D_800DA5B8->fB08[i] == 0 || v >= D_800DA5B8->f8B0[i]) {
            D_800DA5B8->f8B0[i] = v;
            D_800DA5B8->fB08[i] = 1;
            p = &((Off *)(i * sizeof(V3) + (u32)D_800DA5B8))->v;
            p->x = 0;
            p->y = 0x10000;
            p->z = 0;
        }
    }
    math_scale_vector(&D_800DA5B8->f3C4, &D_800DA5B8->f3C4, 0xF851);
}
