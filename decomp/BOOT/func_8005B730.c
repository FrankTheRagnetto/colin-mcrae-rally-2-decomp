/* sys_boot_wait_six_turns - Waits until the current start-up stage has lasted six turns, then asks everyone to move to the next stage. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

s32 sys_get_stage_turns(void *, s32);

void sys_boot_wait_six_turns(u8 *arg0, s32 arg1) {
    s32 var_s0;

    if (sys_get_stage_turns(arg0, arg1 & 0xFF) >= 6U) {
        var_s0 = 0;
        if (*arg0 != 0) {
            do {
                sys_request_state_change(arg0, var_s0 & 0xFF, 0, 2);
                var_s0 += 1;
            } while ((u32) (var_s0 & 0xFF) < (u8) *arg0);
        }
    }
}
