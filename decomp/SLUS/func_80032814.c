/* trk_clear_scenery_list - Clean-up job that empties the list of scenery objects when that part of the game closes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_80049E7C;

s32 trk_clear_scenery_list(void) {
    s32 var_s0;

    var_s0 = trk_count_scenery_objects();
    if (var_s0 > 0) {
        do {
            var_s0 -= 1;
            trk_take_first_scenery_object();
        } while (var_s0 > 0);
    }
    D_80049E7C = 0;
    return 1;
}
