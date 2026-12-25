/* InterruptCallback - Sony library function (LIBETC). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern void *D_8004B258;

void InterruptCallback(void) {
    M2C_FIELD(D_8004B258, M2C_UNK (**)(), 8)();
}
