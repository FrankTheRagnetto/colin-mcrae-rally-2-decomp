/* cam_snap_on_car_view - Turns an on-car camera straight to the car's direction: forward, or backward for the look-behind view; the view over the bonnet also tips down about 10 degrees. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 m[3][3]; s32 t[3]; } Mtx;
typedef struct { u8 id; u8 pad1[7]; Mtx m; } Cam;
extern u8 D_800DA680[];

void cam_snap_on_car_view(Cam *arg0, Mtx *arg1) {
    arg0->m = *arg1;
    if (D_800DA680[arg0->id] == 2) {
        arg0->m.m[0][0] = arg1->m[0][2];
        arg0->m.m[1][0] = arg1->m[1][2];
        arg0->m.m[2][0] = arg1->m[2][2];
        arg0->m.m[0][2] = -arg1->m[0][0];
        arg0->m.m[1][2] = -arg1->m[1][0];
        arg0->m.m[2][2] = -arg1->m[2][0];
    } else {
        arg0->m.m[0][0] = -arg1->m[0][2];
        arg0->m.m[1][0] = -arg1->m[1][2];
        arg0->m.m[2][0] = -arg1->m[2][2];
        arg0->m.m[0][2] = arg1->m[0][0];
        arg0->m.m[1][2] = arg1->m[1][0];
        arg0->m.m[2][2] = arg1->m[2][0];
    }
    math_pitch_transform(&arg0->m, D_800DA680[arg0->id] == 0 ? 0x71 : 0);
    cam_place_on_car(arg0, arg1);
}
