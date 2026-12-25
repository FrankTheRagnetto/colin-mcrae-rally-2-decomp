/* menu_is_results_top_page - Tells whether the after-race menu is still on its first page, so that the pad only drives the replay view while no other page is open. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D718C;
extern M2C_UNK D_800DED64;

s32 menu_is_results_top_page(void) {
    return D_800D718C == (s32) &D_800DED64;
}
