/* menu_leave_vibration_page - Leaves the controller page of the pause menu by itself, back to the main pause menu, if the pausing player's controller can no longer vibrate (for example, unplugged). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800D6B78;
extern M2C_UNK D_800D91AC;

void menu_leave_vibration_page(void) {
    if (!(pad_can_vibrate(D_800D6B78) & 0xFF)) {
        menu_request_page(&D_800D91AC);
    }
}
