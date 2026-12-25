/* cam_copy_car_body_pose - Copies the exact position and tilt of a car's body, for cameras that are fixed to the car. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u8 p0[0x6F4]; void *x6F4; } Car;
extern Car *D_800DE5D0[];
void math_get_matrix(void *, void *);

void *cam_copy_car_body_pose(void *arg0, u8 arg1) {
    math_get_matrix(arg0, D_800DE5D0[arg1]->x6F4);
    return arg0;
}
