/* ai_init_rivals - Gets the computer rivals ready when an arcade race with rivals is loaded. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK ai_stub_cleanup_yes;

void ai_init_rivals(void) {
    ai_reset_rival_state();
    sys_register_cleanup(&ai_stub_cleanup_yes, 0);
}
