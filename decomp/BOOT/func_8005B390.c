/* sys_boot_state_startup - Start-up stage that does the real work: it hands over to the piece that prepares the game, plays the films and loads the settings. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void sys_run_boot_sequence(s32, s32);

void sys_boot_state_startup(s32 arg0, s32 arg1) {
    sys_run_boot_sequence(arg0, arg1 & 0xFF);
}
