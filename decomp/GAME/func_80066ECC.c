/* menu_open_pause_page - When the pause menu opens, puts the cursor on the continue line, then remembers where the cursor is. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D6B88;
s32 menu_find_line_index(void *, s32);

void menu_open_pause_page(void *arg0, s32 arg1) {
    if (!(arg1 & 0xFF)) {
        M2C_FIELD(arg0, s8 *, 7) = menu_find_line_index(arg0, 6);
    }
    D_800D6B88 = M2C_FIELD(arg0, s8 *, 7);
}
