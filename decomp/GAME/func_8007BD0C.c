/* math_blend_transforms - Mixes two placements (direction and position) by given amounts, keeping the result a clean rotation; used to make cameras follow and glide smoothly. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V3;
extern V3 D_800DA9E4;
extern V3 D_800DA9F4;
extern V3 D_800DAA04;
extern V3 D_800DAA14;
extern V3 D_800DAA24;
extern V3 D_800DAA34;
void math_get_matrix_position(V3 *, s32);
void math_get_matrix_x_axis(V3 *, s32);
void math_get_matrix_y_axis(V3 *, s32);
void math_get_matrix_z_axis(V3 *, s32);
void func_8002E2A8(V3 *, s32);
void math_set_matrix_x_axis(V3 *, s32);
void math_set_matrix_z_axis(V3 *, s32);
void math_set_matrix_y_axis(V3 *, s32);

void math_blend_transforms(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, u8 arg6) {
    math_get_matrix_x_axis(&D_800DA9E4, arg1);
    math_get_matrix_x_axis(&D_800DA9F4, arg2);
    D_800DAA04.x = D_800DA9F4.x - D_800DA9E4.x;
    D_800DAA04.y = D_800DA9F4.y - D_800DA9E4.y;
    D_800DAA04.z = D_800DA9F4.z - D_800DA9E4.z;
    math_scale_vector(&D_800DAA04, &D_800DAA04, arg3);
    D_800DAA04.x += D_800DA9E4.x;
    D_800DAA04.y += D_800DA9E4.y;
    D_800DAA04.z += D_800DA9E4.z;
    if (arg6) {
        math_get_matrix_z_axis(&D_800DA9E4, arg1);
        math_get_matrix_z_axis(&D_800DA9F4, arg2);
        D_800DAA24.x = D_800DA9F4.x - D_800DA9E4.x;
        D_800DAA24.y = D_800DA9F4.y - D_800DA9E4.y;
        D_800DAA24.z = D_800DA9F4.z - D_800DA9E4.z;
        math_scale_vector(&D_800DAA24, &D_800DAA24, arg4);
        D_800DAA24.x += D_800DA9E4.x;
        D_800DAA24.y += D_800DA9E4.y;
        D_800DAA24.z += D_800DA9E4.z;
        math_divide_vector(&D_800DAA24, &D_800DAA24, math_vector_length(&D_800DAA24));
        math_cross_product(&D_800DAA14, &D_800DAA24, &D_800DAA04);
        math_divide_vector(&D_800DAA14, &D_800DAA14, math_vector_length(&D_800DAA14));
    } else {
        math_get_matrix_y_axis(&D_800DA9E4, arg1);
        math_get_matrix_y_axis(&D_800DA9F4, arg2);
        D_800DAA14.x = D_800DA9F4.x - D_800DA9E4.x;
        D_800DAA14.y = D_800DA9F4.y - D_800DA9E4.y;
        D_800DAA14.z = D_800DA9F4.z - D_800DA9E4.z;
        math_scale_vector(&D_800DAA14, &D_800DAA14, arg4);
        D_800DAA14.x += D_800DA9E4.x;
        D_800DAA14.y += D_800DA9E4.y;
        D_800DAA14.z += D_800DA9E4.z;
        math_divide_vector(&D_800DAA14, &D_800DAA14, math_vector_length(&D_800DAA14));
        math_cross_product(&D_800DAA24, &D_800DAA04, &D_800DAA14);
        math_divide_vector(&D_800DAA24, &D_800DAA24, math_vector_length(&D_800DAA24));
    }
    math_cross_product(&D_800DAA04, &D_800DAA14, &D_800DAA24);
    math_get_matrix_position(&D_800DA9E4, arg1);
    math_get_matrix_position(&D_800DA9F4, arg2);
    D_800DAA34.x = D_800DA9F4.x - D_800DA9E4.x;
    D_800DAA34.y = D_800DA9F4.y - D_800DA9E4.y;
    D_800DAA34.z = D_800DA9F4.z - D_800DA9E4.z;
    math_scale_vector(&D_800DAA34, &D_800DAA34, arg5);
    D_800DAA34.x += D_800DA9E4.x;
    D_800DAA34.y += D_800DA9E4.y;
    D_800DAA34.z += D_800DA9E4.z;
    math_set_identity_transform(arg0);
    math_set_matrix_x_axis(&D_800DAA04, arg0);
    math_set_matrix_y_axis(&D_800DAA14, arg0);
    math_set_matrix_z_axis(&D_800DAA24, arg0);
    func_8002E2A8(&D_800DAA34, arg0);
}
