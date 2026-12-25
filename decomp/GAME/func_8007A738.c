/* cam_update_cockpit_view - Every tick, updates the view from inside the car: steering wheel and hand, wipers, then the camera at the driver's head. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800DA9A0[];

void cam_update_cockpit_view(void *arg0, M2C_UNK arg1) {
    u8 temp_a0;

    temp_a0 = M2C_FIELD(arg0, u8 *, 2);
    if (D_800DA9A0[temp_a0] != 0) {
        cam_animate_steering_and_hand(temp_a0);
        cam_animate_wipers(M2C_FIELD(arg0, u8 *, 2));
        cam_update_cockpit_stub(M2C_FIELD(arg0, u8 *, 2));
        cam_place_in_cockpit(arg0, arg1);
    }
}
