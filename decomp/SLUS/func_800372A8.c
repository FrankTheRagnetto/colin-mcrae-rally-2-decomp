/* _padSendAtLoadInfo - Sony library function (LIBPAD). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void _padSendAtLoadInfo(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0x46);
    switch (temp_v1) {                              /* irregular */
    case 2:
        func_80037B68(arg0);
        return;
    case 3:
        func_80037B7C(arg0, M2C_FIELD(arg0, u8 *, 0xE4));
        return;
    case 4:
        func_80037BBC(arg0, M2C_FIELD(arg0, u8 *, 0x47));
        return;
    }
}
