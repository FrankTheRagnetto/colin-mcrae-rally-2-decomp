/* text_free_race_texts - Gives back the memory used by the race's words when the race closes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D6BEC;

s32 text_free_race_texts(void) {
    if (D_800D6BEC != 0) {
        sys_free_memory(D_800D6BEC);
        D_800D6BEC = 0;
    }
    text_free_line_table();
    return 1;
}
