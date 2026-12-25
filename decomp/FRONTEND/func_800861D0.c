/* menu_open_records_menu - Opens the records menu: starts from the first level and, for a player's own records, prepares the codes that go with each time. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8009AE80;

void menu_open_records_menu(void) {
    D_8009AE80 = 0;
    if (menu_is_profile_editing() & 0xFF) {
        menu_build_record_codes();
    }
}
