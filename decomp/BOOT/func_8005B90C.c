/* text_free_boot_text - Throws away the start-up text and its line table to give the memory back. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8005CE78;

s32 text_free_boot_text(void) {
    if (D_8005CE78 != 0) {
        sys_free_memory(D_8005CE78);
        D_8005CE78 = 0;
    }
    text_free_line_table();
    return 1;
}
