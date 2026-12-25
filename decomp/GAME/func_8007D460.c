/* cam_enter_view - When a new view takes over, hides or shows the right parts: cockpit in and body out for the cockpit view, body hidden for views fixed to the car. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void cam_enter_view(void *arg0) {
    s32 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s32 *, 4);
    switch (temp_v0) {
    case 3:
        cam_finish_cockpit_view();
        return;
    case 2:
        cam_finish_bonnet_view();
        return;
    case 1:
    case 10:
        cam_finish_bare_view();
        return;
    case 7:
        cam_enter_trackside_view();
        /* fallthrough */
    default:
        return;
    }
}
