/* func_800376A8 -  (a best reading, not sure) */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
void func_800376A8(void *arg0) {
    switch (M2C_FIELD(arg0, u8 *, 0x46)) {
    case 2:
        func_80037B7C(arg0, M2C_FIELD(arg0, u8 *, 0x47));
        return;
    case 3:
        func_80037B9C(arg0, M2C_FIELD(arg0, u8 *, 0x47));
        return;
    case 4:
        if (M2C_FIELD(arg0, u8 *, 0x48) == 0) {
            func_80037BBC(arg0, M2C_FIELD(arg0, u8 *, 0x47));
            return;
        }
        func_80037BDC(arg0);
        return;
    }
}
