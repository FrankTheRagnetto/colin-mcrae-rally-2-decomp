/* menu_get_previous_main_choice - Tells which main menu entry was chosen before the current one and when the change happened, so the menu can be drawn moving between the two. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80098828;
extern s32 D_8009AF54;

void menu_get_previous_main_choice(s32 *arg0, s32 *arg1) {
    *arg0 = D_80098828;
    *arg1 = D_8009AF54;
}
