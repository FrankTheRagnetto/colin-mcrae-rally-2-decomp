/* menu_update_track_list_scroll - Every frame, keeps the rolling list of arcade track names sliding towards the one now highlighted. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_update_track_list_scroll(void) {
    menu_slide_title(menu_get_arcade_track_strip());
}
