/* gfx_free_night_buffer - Gives back a block of memory that was set aside when the lights of a night stage were created for a single full-screen view. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800D6B14;
extern s32 D_800E50FC;

void gfx_free_night_buffer(void) {
    if (D_800E50FC != 0) {
        sys_free_memory(D_800E50FC);
        D_800E50FC = 0;
    }
    D_800D6B14 = 0;
}
