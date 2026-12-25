/* menu_get_arcade_surfaces - Gives the arcade track choice screen the list of road surfaces of a track, each with its percentage, and how many there are. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_80098D68[];

u8 menu_get_arcade_surfaces(u8 **arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = arg1 * 0x24;
    *arg0 = temp_v0 + D_80098D68;
    return (D_80098D68 + temp_v0)[-2];
}
