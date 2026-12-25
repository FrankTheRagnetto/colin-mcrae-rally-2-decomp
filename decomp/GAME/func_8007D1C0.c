/* cam_snap_view - Puts one camera straight into its proper place and direction with no smoothing, whatever kind of view it is; used when the car is put back on the road or the race restarts. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void cam_snap_view(void *arg0) {
    u8 sp10[0x30];
    s32 temp_v0;
    u8 temp_s0;

    temp_s0 = M2C_FIELD(arg0, u8 *, 2);
    cam_copy_car_body_pose(sp10, temp_s0);
    temp_v0 = M2C_FIELD(arg0, s32 *, 4);
    switch (temp_v0) {
    case 4:
    case 5:
    case 6:
        cam_snap_chase_view(arg0, cam_get_follow_pose(temp_s0 & 0xFF));
        return;
    case 3:
        cam_snap_cockpit_view(arg0, cam_get_follow_pose(temp_s0 & 0xFF));
        return;
    case 1:
    case 2:
    case 10:
        cam_snap_on_car_view(arg0, sp10);
        return;
    case 7:
        cam_snap_trackside_aim(arg0, cam_get_follow_pose(temp_s0 & 0xFF));
        /* fallthrough */
    default:
        return;
    }
}
