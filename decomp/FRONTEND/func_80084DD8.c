/* menu_update_stage_list - While the list of stages is open, keeps it sliding smoothly to the highlighted stage. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_update_stage_list(void) {
    menu_slide_title(menu_get_stage_strip());
}
