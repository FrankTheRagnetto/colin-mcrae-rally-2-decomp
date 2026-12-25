/* car_clear_carried_state - Wipes the stored car condition of all four players, so that everybody starts again with a fresh car. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_8004FE54[];

void car_clear_carried_state(void) {
    u8 *var_s0;
    s32 var_s1;

    var_s1 = 0;
    var_s0 = D_8004FE54;
    do {
        sys_fill_memory(var_s0, 0, 0x148);
        var_s1 += 1;
        var_s0 += 0x148;
    } while (var_s1 < 4);
}
