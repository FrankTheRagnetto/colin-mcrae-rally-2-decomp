/* menu_leave_service_to_race - Closes the service area: stores the repaired condition and the chosen set-up of the cars, cleans up and moves on to the race. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8007BF6C;

void menu_leave_service_to_race(s32 arg0, s32 arg1) {
    gfx_redisplay_last_frame();
    gfx_redisplay_last_frame();
    gfx_set_background_dimmed(1, 0x78, 0x90, 0xB5);
    menu_store_repaired_cars();
    menu_store_car_setups();
    sys_run_cleanups(D_8007BF6C);
    sys_request_state_change(arg0, arg1 & 0xFF, 0, 2);
    sys_set_program(4);
}
