/* menu_skip_missing_pause_line - Makes the pause menu cursor jump over the controller line when the pausing player's controller cannot vibrate, in whichever direction the cursor was moving. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s8 p0[7]; s8 sel; } M;
extern u8 D_800D6B78;
extern s32 D_800D6B88;

void menu_skip_missing_pause_line(M *arg0) {
    if (arg0->sel == 2 && !(pad_can_vibrate(D_800D6B78) & 0xFF)) {
        if (D_800D6B88 < arg0->sel) arg0->sel++;
        else arg0->sel--;
    }
    D_800D6B88 = arg0->sel;
}
