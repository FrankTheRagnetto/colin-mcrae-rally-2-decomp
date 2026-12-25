/* cam_place_chase_view - Places a camera that follows the car from outside, at its distance and height behind the car, and tips it if it is the player's own adjusted view. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 x, y, z, w; } V4;
extern u8 D_800DA6B8[];
extern s16 D_800DA6C0[];
extern V3 D_800DA718[];
extern V3 D_800DA748[];
void math_get_matrix_position(void *, void *);
void math_set_matrix_x_axis(void *, void *);
void math_set_matrix_z_axis(void *, void *);
void math_set_matrix_y_axis(void *, void *);

void cam_place_chase_view(u8 *arg0, V4 *arg1) {
    s32 m[12];
    V4 a;
    V4 b;
    V4 c;
    V4 d;
    u8 n;
    s32 v;

    n = arg0[0];
    cam_get_chase_offset(&d, arg0);
    math_set_identity_transform(m);
    func_8002E2A8(&d, m);
    math_cross_product(&c, &D_800DA718[n], &D_800DA748[n]);
    math_set_matrix_x_axis(&c, arg0 + 8);
    math_set_matrix_y_axis(&D_800DA718[n], arg0 + 8);
    math_set_matrix_z_axis(&D_800DA748[n], arg0 + 8);
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    math_combine_transforms(arg0 + 8, m, arg0 + 8);
    math_get_matrix_position(&a, arg0 + 8);
    math_get_matrix_position(&b, arg1);
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
    func_8002E2A8(&a, arg0 + 8);
    if (D_800DA6B8[n] == 4) {
        math_pitch_transform(arg0 + 8, D_800DA6C0[arg0[1]]);
    }
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    M2C_FIELD(arg0, s32 *, 0x44) = 0xB333;
    M2C_FIELD(arg0, s32 *, 0x3C) = 0x10000;
    M2C_FIELD(arg0, s32 *, 0x48) = 0x10000;
    v = d.z;
    if (v < 0) {
        v = -v;
    }
    M2C_FIELD(arg0, s32 *, 0x4C) = v;
    M2C_FIELD(arg0, s32 *, 0x40) = v - 0x10000;
}
