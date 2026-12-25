/* sys_init_stage_machine - Puts together a stage machine, the mechanism that runs start-up, race and set-up step by step: how many entries, their list, what each stage does and which event leads to which stage. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
void sys_init_stage_machine(void *arg0, s8 arg1, s32 arg2, s32 arg3, s32 arg4) {
    M2C_FIELD(arg0, s8 *, 0) = arg1;
    M2C_FIELD(arg0, s32 *, 4) = arg2;
    M2C_FIELD(arg0, s32 *, 8) = arg3;
    M2C_FIELD(arg0, s32 *, 0xC) = arg4;
}
