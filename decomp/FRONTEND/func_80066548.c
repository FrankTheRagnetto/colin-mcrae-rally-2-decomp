/* menu_request_exit - Asks to leave the menus and notes why: a race was chosen, a saved game was loaded, or the self-playing demo starts. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_80090EF8;
extern s8 D_80090EF9;
extern s8 D_80090EFA;

void menu_request_exit(s8 arg0, s8 arg1, s8 arg2) {
    s32 temp_a0;

    temp_a0 = menu_get_state_machine();
    D_80090EF8 = arg0;
    D_80090EF9 = arg1;
    D_80090EFA = arg2;
    sys_request_state_change(temp_a0, 0, 0, 2);
    gfx_redisplay_last_frame();
    gfx_redisplay_last_frame();
    gfx_enable_background_fill(0);
}
