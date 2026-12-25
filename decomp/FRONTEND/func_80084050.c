/* menu_allow_split_screen_row - Lets the players choose to race at the same time only while at least two controllers are plugged in. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 pad[0x14]; u32 lo : 16; u32 bit : 1; u32 hi : 15; } S;
u32 pad_get_connected_mask(void);

void menu_allow_split_screen_row(S *arg0) {
    if (pad_get_connected_mask() >= 2) {
        arg0->bit = 1;
    } else {
        arg0->bit = 0;
    }
}
