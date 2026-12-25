/* trk_take_first_scenery_object - Removes the newest scenery object from the list and hands it over. The sky loader uses it to keep its sky models out of the scenery. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80049E30;

s32 trk_take_first_scenery_object(void) {
    s32 temp_s0;

    temp_s0 = D_80049E30;
    sys_list_remove(&D_80049E30, temp_s0);
    return temp_s0;
}
