/* cam_is_view_available - Says whether a camera view can be used now: the cockpit needs its model loaded, and the trackside view needs a stage that has trackside cameras. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
s32 cam_get_trackside_count(void);
u8 cam_is_view_available(u8 arg0, s32 arg1) {
    s32 r;
    s32 v;

    r = 0;
    switch (arg1) {
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
    case 10:
        r = 1;
        break;
    case 7:
        v = cam_get_trackside_count() != 0;
        goto set;
    case 3:
        v = cam_has_cockpit_view(arg0);
set:
        r = v;
        break;
    }
    return r;
}
