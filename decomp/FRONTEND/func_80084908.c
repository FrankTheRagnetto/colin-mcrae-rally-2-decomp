/* menu_update_driver_full_name - While the longer driver name is being typed, keeps the name stored in the profile and the copy shown on the screen the same. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80054B6C;
extern u8 D_8009AF45;
extern M2C_UNK D_8009B500;

void menu_update_driver_full_name(void) {
    if (D_8009AF45 != 0) {
        strcpy(&D_80054B6C, save_get_player_typed_name(menu_get_edited_player() & 0xFF));
        save_set_player_typed_name(menu_get_edited_player() & 0xFF, &D_80054B6C);
        strcpy(&D_8009B500, &D_80054B6C);
    }
}
