/* text_free_race_fonts - Gives back the memory used by the race's letter styles when the race closes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D6CA8;

void text_free_race_fonts(void) {
    if (D_800D6CA8 != 0) {
        sys_free_memory(D_800D6CA8);
        D_800D6CA8 = 0;
    }
}
