/* menu_open_driver_initials - Opens the page where a driver types three initials: starts with a blank entry, or puts the cursor on the last key if the player has come back from the next page. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8005B42C;
extern s32 D_8009883C;

void menu_open_driver_initials(void *arg0, s32 arg1) {
    menu_set_active_pad(D_8009883C);
    menu_set_diagonals_allowed(1);
    menu_set_name_entry_active(1);
    if (arg1 & 0xFF) {
        M2C_FIELD(arg0, s8 *, 7) = 2;
        M2C_FIELD(arg0, s8 *, 0x43) = (s8) (M2C_FIELD(arg0, u8 *, 0x42) - 1);
        return;
    }
    M2C_FIELD(arg0, s8 *, 7) = 0;
    M2C_FIELD(arg0, s8 *, 0x1B) = 0;
    save_set_player_name(menu_get_edited_player() & 0xFF, &D_8005B42C);
}
