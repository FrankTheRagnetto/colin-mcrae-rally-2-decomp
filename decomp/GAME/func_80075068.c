/* car_check_wall_ends - Checks both ends of a wall and lets the car crash into whichever is within its reach. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V;
typedef struct { u8 p0[0x2A4]; V pos; u8 p1[0x70C - 0x2B0]; s32 rad; } Car;
extern Car *D_800DA5B8;
extern V D_800DA60C;
extern V D_800DA61C;
s32 math_mul_fixed(s32, s32);
s32 math_dot_product(V *, V *);
u8 car_hit_wall_end(V *, V *, s32, s8);
#define IN(v, r) (((v) >= 0 && (v) <= (r)) || ((v) < 0 && -(v) <= (r)))

s32 car_check_wall_ends(s8 arg0) {
    V d;
    s32 r, rr;
    u8 a, b;

    r = D_800DA5B8->rad;
    rr = math_mul_fixed(r, r);
    b = 0;
    a = 0;
    d.x = D_800DA60C.x - D_800DA5B8->pos.x;
    d.y = D_800DA60C.y - D_800DA5B8->pos.y;
    d.z = D_800DA60C.z - D_800DA5B8->pos.z;
    d.y = 0;
    if (IN(d.x, r) && IN(d.y, r) && IN(d.z, r)) {
        if (math_dot_product(&d, &d) < rr) {
            a = car_hit_wall_end(&D_800DA60C, &D_800DA61C, 0, arg0);
        }
    }
    d.x = D_800DA61C.x - D_800DA5B8->pos.x;
    d.y = D_800DA61C.y - D_800DA5B8->pos.y;
    d.z = D_800DA61C.z - D_800DA5B8->pos.z;
    d.y = 0;
    if (IN(d.x, r) && IN(d.y, r) && IN(d.z, r)) {
        if (math_dot_product(&d, &d) < rr) {
            b = car_hit_wall_end(&D_800DA61C, &D_800DA60C, 1, arg0);
        }
    }
    if (a || b) {
        return 1;
    }
    return 0;
}
