/* menu_set_main_choice - Sets the remembered main menu entry, both the previous and the current one, so that no move is shown when the menus start. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80098828;
extern s32 D_8009882C;

void menu_set_main_choice(s32 arg0) {
    D_80098828 = arg0;
    D_8009882C = arg0;
}
