/* ai_launch_rivals - Sets the rivals' starting revs again and, when the race really starts, sends them off in first gear; on a restart it only rolls new revs. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void ai_launch_rivals(s32 arg0) {
    ai_set_rival_start_revs(1, arg0 & 0xFF);
}
