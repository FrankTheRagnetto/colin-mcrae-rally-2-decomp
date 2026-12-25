/* sys_get_stage_turns - Tells how many turns an entry of a stage machine has spent in its current stage. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
s32 sys_get_stage_turns(void *arg0, s32 arg1) {
    return M2C_FIELD((((arg1 & 0xFF) * 8) + M2C_FIELD(arg0, s32 *, 4)), s32 *, 4);
}
