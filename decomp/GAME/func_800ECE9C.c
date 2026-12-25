/* ai_place_car_body - Puts the visible body of a rival car in its place: follows the car's direction, adds the body lean when it is on the ground, and lifts it to its ride height. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V3;
typedef struct { u8 pad[0x24]; V3 t; } Mtx2;
typedef struct {
    u8 p0[0x2A4]; V3 f2A4; u8 p1[0x31C - 0x2B0];
    V3 f31C, f328, f334; u8 p2[0x6F0 - 0x340];
    s32 f6F0; Mtx2 *f6F4; u8 p3[0x930 - 0x6F8];
    s32 f930; u8 p4[0xAF6 - 0x934]; u8 fAF6;
} Car;
extern Car *D_800DB1CC;
void math_get_matrix_x_axis(void *, void *);
void math_get_matrix_y_axis(void *, void *);
void math_get_matrix_z_axis(void *, void *);
void math_set_matrix_x_axis(void *, void *);
void math_set_matrix_z_axis(void *, void *);
void math_set_matrix_y_axis(void *, void *);

void ai_place_car_body(void) {
    V3 v;
    V3 m[3];
    s32 i;

    if (D_800DB1CC->fAF6 != 0) {
        math_get_matrix_x_axis(&m[0], D_800DB1CC->f6F4);
        math_get_matrix_y_axis(&m[1], D_800DB1CC->f6F4);
        math_get_matrix_z_axis(&m[2], D_800DB1CC->f6F4);
        for (i = 0; i < 3; i++) {
            math_rotate_vector(&v, &m[i], D_800DB1CC->f6F0);
            m[i] = v;
        }
        math_set_matrix_x_axis(&m[0], D_800DB1CC->f6F4);
        math_set_matrix_y_axis(&m[1], D_800DB1CC->f6F4);
        math_set_matrix_z_axis(&m[2], D_800DB1CC->f6F4);
    } else {
        math_set_matrix_x_axis(&D_800DB1CC->f31C, D_800DB1CC->f6F4);
        math_set_matrix_y_axis(&D_800DB1CC->f328, D_800DB1CC->f6F4);
        math_set_matrix_z_axis(&D_800DB1CC->f334, D_800DB1CC->f6F4);
    }
    math_scale_vector(&v, &D_800DB1CC->f328, D_800DB1CC->f930);
    v.x += D_800DB1CC->f2A4.x;
    v.y += D_800DB1CC->f2A4.y;
    v.z += D_800DB1CC->f2A4.z;
    D_800DB1CC->f6F4->t.x = v.x;
    D_800DB1CC->f6F4->t.y = v.y;
    D_800DB1CC->f6F4->t.z = v.z;
}
