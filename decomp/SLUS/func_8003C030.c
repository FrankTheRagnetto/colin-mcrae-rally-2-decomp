/* _putchar_flash - Sony library function (LIBC2). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
M2C_UNK write(M2C_UNK, M2C_UNK *, s32);             /* extern */
extern s32 D_8004B28C;
extern M2C_UNK D_8005A084;

void _putchar_flash(void) {
    if (D_8004B28C > 0) {
        write(1, &D_8005A084, D_8004B28C);
        D_8004B28C = 0;
    }
}
