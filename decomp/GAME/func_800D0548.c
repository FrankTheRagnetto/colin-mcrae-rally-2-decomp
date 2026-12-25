/* gfx_draw_all_skid_marks - Goes through the cars in the race and draws their tyre marks, though in this version only the first car has any. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

s16 car_get_count(void);
void gfx_draw_skid_marks(s32);
void gfx_draw_all_skid_marks(void) {
    s32 var_s0;

    var_s0 = 0;
loop_1:
    if (var_s0 < car_get_count()) {
        if (var_s0 <= 0) {
            gfx_draw_skid_marks(var_s0);
        }
        var_s0 += 1;
        goto loop_1;
    }
}
