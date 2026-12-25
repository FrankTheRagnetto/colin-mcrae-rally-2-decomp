/* menu_open_profile_page - Opens the player profile menu and lets the save line be chosen only if the profile has changes not saved yet. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
void menu_open_profile_page(void *arg0, u8 arg1) {
    if (arg1 == 0) {
        M2C_FIELD(arg0, s8 *, 7) = 0;
        if (save_is_profile_changed(0) & 0xFF) {
            M2C_FIELD(arg0, s32 *, 0x50) |= 0x10000;
        } else {
            M2C_FIELD(arg0, s32 *, 0x50) &= 0xFFFEFFFF;
        }
    }
}
