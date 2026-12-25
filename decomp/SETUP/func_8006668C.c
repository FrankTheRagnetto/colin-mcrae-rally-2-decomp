/* car_load_bent_suspension - Reads how worn the four suspension corners were after the last stage and turns that into how much each corner of the shown car sinks or rises. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 pad[0x10C]; u8 b[4]; } Q;
typedef struct { u8 pad[0x22C]; s32 v[4]; u8 pad2[0x40]; } E;
extern E D_8007A150[];
Q *car_get_carried_state(s32);

void car_load_bent_suspension(s32 arg0) {
    E *e = &D_8007A150[arg0];
    Q *q = car_get_carried_state(arg0);
    s32 i;

    for (i = 0; i < 4; i++) {
        e->v[i] = math_div_fixed(((Q *)(i + (u32)q))->b[0] << 0x10, 0xFF0000);
    }
    e->v[0] = math_mul_fixed(e->v[0], math_mul_fixed(0x3333, 0xFFFF0000));
    e->v[1] = math_mul_fixed(e->v[1], math_mul_fixed(0x3333, 0xFFFF0000));
    e->v[2] = math_mul_fixed(e->v[2], math_mul_fixed(0x3333, 0x8000));
    e->v[3] = math_mul_fixed(e->v[3], math_mul_fixed(0x3333, -0x8000));
}
