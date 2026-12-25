/* cam_prepare_next_view - Gets the new view ready from the one being left, for example carrying over the chase camera's direction so the change does not jump. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void cam_prepare_next_view(void *arg0, M2C_UNK arg1) {
    s32 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s32 *, 4);
    switch (temp_v0) {
    case 4:
    case 5:
        cam_prepare_chase_view(arg0, arg1, cam_get_follow_pose(M2C_FIELD(arg0, u8 *, 2)));
        return;
    case 3:
        cam_prepare_cockpit_view(arg0);
        return;
    case 1:
    case 2:
    case 10:
        cam_prepare_on_car_view(arg0, arg1);
        return;
    case 7:
        cam_prepare_trackside_view(arg0, arg1);
        /* fallthrough */
    default:
        return;
    }
}
