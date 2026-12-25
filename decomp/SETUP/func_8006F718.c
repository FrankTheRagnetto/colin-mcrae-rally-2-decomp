/* menu_service_draw - Draws whichever service area page is open. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80077CAC;

void menu_service_draw(void) {
    menu_draw_page(D_80077CAC);
}
