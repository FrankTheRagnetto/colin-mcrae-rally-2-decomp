/* menu_show_next_records_level - On a records page, confirm switches to the next of the three levels, going round, with a sound. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u32 D_8009AE80;

void menu_show_next_records_level(void) {
    u32 temp_v0;

    temp_v0 = D_8009AE80 + 1;
    D_8009AE80 = temp_v0;
    if (temp_v0 >= 3U) {
        D_8009AE80 = 0;
    }
    menu_play_sound(5);
}
