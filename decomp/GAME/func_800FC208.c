/* race_exit_knockout - After the screen has faded out, marks the knockout tournament as over and takes all players out of the race program. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern s8 D_800D7252;
extern u8 *D_800E18F4;
s32 *race_get_knockout_bracket(void);
void race_request_exit(void);
void sys_request_state_change(u8 *, u8, s32, s32);

void race_exit_knockout(void) {
    s32 *p;
    s32 i;

    p = race_get_knockout_bracket();
    D_800D7252 = 0;
    *p |= 0x800000;
    race_request_exit();
    gfx_enable_background_fill(0);
    for (i = 0; i < *D_800E18F4; i++) {
        sys_request_state_change(D_800E18F4, i, 1, 2);
    }
}
