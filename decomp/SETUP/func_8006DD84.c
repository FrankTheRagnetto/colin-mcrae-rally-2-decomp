/* menu_draw_stage_overview - Draws a separate screen with the page titles, the rally name, the list of stages and the details of the chosen stage; nothing was seen opening it. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_draw_stage_overview(s32 arg0) {
    menu_draw_service_header(0);
    menu_draw_stage_forecast_page(arg0);
}
