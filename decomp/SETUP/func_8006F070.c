/* menu_service_get_shown_time - Gives the repair time currently shown on the service clock, which rolls towards the real value. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8007C1FC;

s32 menu_service_get_shown_time(void) {
    return D_8007C1FC;
}
