/* func_800433C4 -  (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
s32 func_800433C4(s32 arg0) {
    s32 var_v1;

    var_v1 = 0;
    if (arg0 != 1) {
        if (arg0 < 2) {
            if (arg0 != 0) {
                var_v1 = arg0 | 0x8000;
            }
        } else {
            var_v1 = 1;
            if (arg0 != 2) {
                var_v1 = arg0 | 0x8000;
                if (arg0 == 4) {
                    var_v1 = 3;
                }
            }
        }
    } else {
        var_v1 = 2;
    }
    return var_v1;
}
