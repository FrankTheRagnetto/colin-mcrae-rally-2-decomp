/* menu_advance_finale_caption - In the scene after the last rally, moves on the timer that makes the closing caption appear bit by bit: difficulty first, then the title, then where each player finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D71C8;
extern u8 D_800E11CC;

void menu_advance_finale_caption(void) {
    if (!(menu_is_slide_running(&D_800E11CC) & 0xFF) && (D_800D71C8 == 0)) {
        menu_start_slide(&D_800E11CC, 0, 0xC8, 0, 0, 0x10000, 1);
    }
    if (menu_is_slide_running(&D_800E11CC) & 0xFF) {
        D_800D71C8 = menu_step_slide(D_800E11CC);
    }
}
