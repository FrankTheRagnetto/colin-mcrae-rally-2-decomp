/* cam_hide_cockpit - When the player has left the cockpit view, hides the cockpit and shows the outside of the car again. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void cam_hide_cockpit(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 4) == 3) {
        cam_leave_cockpit_view();
    }
}
