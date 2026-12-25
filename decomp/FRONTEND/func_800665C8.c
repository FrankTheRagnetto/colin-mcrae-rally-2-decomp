/* menu_reset_cleanup_mark - Sets to zero the mark that says how far back the clean-up goes when the menus close, so everything is cleaned up. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8009A800;

void menu_reset_cleanup_mark(void) {
    D_8009A800 = 0;
}
