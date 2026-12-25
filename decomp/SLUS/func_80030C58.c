/* trk_add_scenery_object - Adds one placed object, such as a tree or a sign, to the list of scenery objects. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80049E30;

void trk_add_scenery_object(s32 arg0) {
    if (arg0 != 0) {
        sys_list_add_first(&D_80049E30, arg0);
    }
}
