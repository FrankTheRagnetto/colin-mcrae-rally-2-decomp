/* sys_boot_state_pass - Start-up stage that hands over to the piece that moves straight on to the next stage. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void sys_boot_advance_all();

void sys_boot_state_pass(u8 *arg0, s32 arg1) {
    sys_boot_advance_all(arg0, arg1 & 0xFF);
}
