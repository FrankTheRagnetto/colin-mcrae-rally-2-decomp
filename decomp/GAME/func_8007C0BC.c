/* math_pitch_transform - Tips a placement up or down by an angle around its own sideways line, without moving it; used to tilt cameras. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 m[9]; s32 t[3]; } M;
typedef struct { s32 x, y, z, w; } V;
extern s16 D_80013140[];
void math_get_matrix_position(V *, M *);
void math_set_matrix_x_axis(V *, M *);
void math_set_matrix_z_axis(V *, M *);
void math_set_matrix_y_axis(V *, M *);
void func_8002E2A8(V *, M *);
void math_set_identity_transform(M *);
void math_combine_transforms(M *, M *, M *);

void math_pitch_transform(M *arg0, s16 arg1) {
    M m;
    V t;
    V v;

    math_get_matrix_position(&t, arg0);
    arg0->t[0] = 0;
    arg0->t[1] = 0;
    arg0->t[2] = 0;
    math_set_identity_transform(&m);
    v.x = 0x10000;
    v.y = 0;
    v.z = 0;
    math_set_matrix_x_axis(&v, &m);
    v.x = 0;
    v.y = D_80013140[(arg1 + 0x400) & 0xFFF] * 4;
    v.z = D_80013140[arg1 & 0xFFF] * 4;
    math_set_matrix_y_axis(&v, &m);
    v.x = 0;
    v.y = -(D_80013140[arg1 & 0xFFF] * 4);
    v.z = D_80013140[(arg1 + 0x400) & 0xFFF] * 4;
    math_set_matrix_z_axis(&v, &m);
    math_combine_transforms(arg0, &m, arg0);
    func_8002E2A8(&t, arg0);
}
