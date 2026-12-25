/* ai_stub_cleanup_yes - Does nothing and always answers yes; it is registered as the clean-up job of the rival cars, which have nothing to clean up. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
s32 ai_stub_cleanup_yes(void) {
    return 1;
}
