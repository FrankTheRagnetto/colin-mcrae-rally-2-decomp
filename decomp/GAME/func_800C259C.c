/* snd_apply_doppler - Bends the pitch of an engine as it comes towards the camera or moves away, like a passing car in real life, but at a quarter of the true strength. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 pad[0x54]; } Car;
typedef struct { u8 pad0[0x2A4]; Vec pos; u8 pad2B0[0x3C4 - 0x2B0]; Vec vel; } Src;
extern Car D_800DACEC[];
u8 race_is_shared_results_stage(void);
void math_get_matrix_position(Vec *, Car *);
Src *car_get(s32);
void cam_get_motion(Vec *, u8);
s32 math_vector_length(Vec *);

static inline s32 scale(s32 v, s32 m) {
    if (m > 0x8000) {
        return math_div_fixed(v, m);
    }
    return v;
}

s32 snd_apply_doppler(s32 arg0, s32 arg1, u16 arg2) {
    Vec d;
    Vec to;
    Vec cv;
    Vec cp;
    Vec n;
    s32 car;
    s32 old;
    s32 k;
    s32 m;

    old = arg2;
    car = arg0;
    if (race_is_shared_results_stage()) {
        car = 1;
    }
    math_get_matrix_position(&cp, &D_800DACEC[car]);
    to.x = cp.x - car_get(arg1)->pos.x;
    to.y = cp.y - car_get(arg1)->pos.y;
    to.z = cp.z - car_get(arg1)->pos.z;
    if (math_get_vector_length(&to) < 0x640000) {
        cam_get_motion(&cv, arg0);
        d.x = cv.x - car_get(arg1)->vel.x;
        d.y = cv.y - car_get(arg1)->vel.y;
        d.z = cv.z - car_get(arg1)->vel.z;
        n.x = d.x;
        n.y = d.y;
        n.z = d.z;
        math_divide_vector(&to, &to, math_vector_length(&to));
        math_divide_vector(&n, &d, math_vector_length(&d));
        k = math_dot_product(&n, &to);
        math_scale_vector(&d, &d, k);
        if (k > 0) {
            m = math_div_fixed(math_get_vector_length(&d), 0xD3D70) + 0x10000;
            arg2 = (scale((arg2 >> 1) << 16, m) >> 16) * 2;
        } else if (k < 0) {
            m = 0x10000 - math_div_fixed(math_get_vector_length(&d), 0xD3D70);
            arg2 = (scale((arg2 >> 1) << 16, m) >> 16) * 2;
        }
        arg2 = old + (arg2 - old) / 4;
    }
    return arg2;
}
