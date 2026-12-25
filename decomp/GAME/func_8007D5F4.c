/* cam_finish_leaving_view - A hook run when the cockpit view has been left; it does nothing in the finished game. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void cam_finish_leaving_view(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 4) == 3) {
        cam_cockpit_stub();
    }
}
