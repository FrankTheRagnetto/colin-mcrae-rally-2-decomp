/* ai_unassign_rival_pads - Marks every car that no player is driving as having no controller; in the demo that is all six cars. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void ai_unassign_rival_pads(void) {
    s32 var_s0;

    var_s0 = 0;
    do {
        if ((var_s0 >= (race_get_view_count() & 0xFF)) || (sys_is_attract_demo() & 0xFF)) {
            car_set_pad_port(var_s0, -1);
        }
        var_s0 += 1;
    } while (var_s0 < 6);
}
