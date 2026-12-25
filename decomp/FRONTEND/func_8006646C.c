/* menu_wait_button_or_five_seconds - Keeps a screen up until the first player presses Cross or five seconds have gone by, then moves on. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern s32 D_8009A808;
s32 sys_get_clock_hundredths(void);
void menu_restart_wait_clock(void);
s32 menu_get_wait_start_time(void);

void menu_wait_button_or_five_seconds(s32 arg0, u8 arg1) {
    D_8009A808 = sys_get_clock_hundredths();
    pad_update_all();
    if ((M2C_FIELD(pad_get_state(0), s32 *, 8) & 0x4000) || ((u32) (D_8009A808 - menu_get_wait_start_time()) >= 0x1F5U)) {
        menu_restart_wait_clock();
        sys_request_state_change(arg0, arg1, 0, 2);
    }
}
