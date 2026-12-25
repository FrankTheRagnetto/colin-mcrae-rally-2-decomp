/* menu_update_rally_list - While the list of rallies is open, makes the highlighted rally the current one and keeps the list sliding smoothly to it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_update_rally_list(void *arg0) {
    trk_set_rally(M2C_FIELD(arg0, u8 *, 7));
    menu_slide_title(menu_get_rally_strip());
}
