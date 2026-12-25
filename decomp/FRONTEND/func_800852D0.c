/* menu_restart_credits_scroll - Starts the long scrolling text page again from the beginning, both when the page opens and when the last line has gone off the top. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80098838;
extern s32 D_8009AF3C;
extern s8 D_8009B584;

void menu_restart_credits_scroll(void) {
    D_8009B584 = 1;
    D_80098838 = 0;
    D_8009AF3C = menu_get_clock();
}
