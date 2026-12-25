/* car_update_matrices - Copies the car's position and facing into the form used for drawing, then leans the bodywork on top of it. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 m[3][3]; V3 t; } Mat;
typedef struct {
    u8 p0[0x2A4]; V3 pos; u8 p2B0[0x6C];
    V3 a, b, c;
    u8 p340[0x3B4]; Mat *mat;
} Car;
extern Car *D_800DB1CC;

void car_update_matrices(void) {
    D_800DB1CC->mat->t.x = D_800DB1CC->pos.x;
    D_800DB1CC->mat->t.y = D_800DB1CC->pos.y;
    D_800DB1CC->mat->t.z = D_800DB1CC->pos.z;
    D_800DB1CC->mat->m[0][0] = D_800DB1CC->a.x;
    D_800DB1CC->mat->m[1][0] = D_800DB1CC->a.y;
    D_800DB1CC->mat->m[2][0] = D_800DB1CC->a.z;
    D_800DB1CC->mat->m[0][1] = D_800DB1CC->b.x;
    D_800DB1CC->mat->m[1][1] = D_800DB1CC->b.y;
    D_800DB1CC->mat->m[2][1] = D_800DB1CC->b.z;
    D_800DB1CC->mat->m[0][2] = D_800DB1CC->c.x;
    D_800DB1CC->mat->m[1][2] = D_800DB1CC->c.y;
    D_800DB1CC->mat->m[2][2] = D_800DB1CC->c.z;
    car_tilt_body_on_springs();
}
