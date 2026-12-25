/* car_reset_loose_panel_counter - Sets one counter linked to the loose body panels back to zero; nothing seen ever raises it, so it looks like a leftover. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800DA404;

void car_reset_loose_panel_counter(void) {
    D_800DA404 = 0;
}
