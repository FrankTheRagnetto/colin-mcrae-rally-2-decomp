/* cam_has_cockpit_view - Tells whether the view from inside the car is available, that is, whether that car's interior was loaded. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800DA9A0[];

u8 cam_has_cockpit_view(u8 arg0) {
    return D_800DA9A0[arg0];
}
