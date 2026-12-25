/* menu_load_display_options - When the display page of the pause menu opens, sets its two switches to the current choices: how the split screen is divided, and miles or kilometres per hour. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u8 p0[3]; u8 val; u8 p4[0x10]; } E;
typedef struct { u8 p0[0x18]; E e[4]; } M;

void menu_load_display_options(M *arg0, u8 arg1) {
    if (arg1 == 0) {
        if (gfx_is_split_stacked() & 0xFF) arg0->e[menu_find_line_index(arg0, 2)].val = 1;
        else arg0->e[menu_find_line_index(arg0, 2)].val = 0;
        if (hud_is_speed_in_mph() & 0xFF) arg0->e[menu_find_line_index(arg0, 4)].val = 1;
        else arg0->e[menu_find_line_index(arg0, 4)].val = 0;
    }
}
