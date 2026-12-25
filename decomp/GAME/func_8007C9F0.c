/* cam_pick_trackside_spot - For the TV-style view, finds the trackside camera nearest the car and cuts to it when it changes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
void cam_pick_trackside_spot(s32 arg0) {
    s32 sp18[4];
    s32 temp_s0;
    s32 temp_s1;
    temp_s0 = arg0 & 0xFF;
    cam_get_view_kind(temp_s0);
    temp_s1 = cam_find_nearest_trackside(cam_get_car_position(sp18, cam_get_watched_car(temp_s0) & 0xFF));
    if (temp_s1 != cam_get_trackside_spot(temp_s0)) {
        cam_change_view(temp_s0, 7, temp_s1, cam_get_watched_car(temp_s0) & 0xFF, 0);
    }
}
