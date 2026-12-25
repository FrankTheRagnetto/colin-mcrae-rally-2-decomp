/* menu_draw_current_page - Draws the menu page that is open now. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80098848;

void menu_draw_current_page(void) {
    menu_draw_page(D_80098848);
}
