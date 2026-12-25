/* cam_place_view - Places one camera at its spot for its kind of view, without turning it any further towards the car. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void cam_place_view(void *arg0) {
    s32 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s32 *, 4);
    switch (temp_v0) {
    case 4:
    case 5:
    case 6:
        cam_place_chase_view();
        return;
    case 3:
        cam_place_in_cockpit();
        return;
    case 1:
    case 2:
    case 10:
        cam_place_on_car();
        return;
    case 7:
        cam_build_trackside_view();
        /* fallthrough */
    default:
        return;
    }
}
