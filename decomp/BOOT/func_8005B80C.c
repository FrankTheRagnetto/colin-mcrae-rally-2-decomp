/* sys_leave_boot_program - Ends start-up: runs the clean-up jobs registered since power-on and chooses which part of the game runs next. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8006E09C;

void sys_leave_boot_program(s32 arg0, s32 arg1) {
    sys_run_cleanups(D_8006E09C);
    sys_request_state_change(arg0, arg1 & 0xFF, 0, 2);
    sys_set_program(1);
}
