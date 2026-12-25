/* func_800387E0 -  (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
void func_800387E0(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0x37);
    M2C_FIELD(arg0, u8 *, 0x37) = 0U;
    M2C_FIELD(arg0, u8 *, 0x38) = temp_v0;
}
