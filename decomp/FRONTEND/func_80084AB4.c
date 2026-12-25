/* menu_open_driver_birth_date - Opens the date page of a new driver: shows the month and year stored in the profile, always starts on day 1, and gives control to that driver's pad. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_8009B588;
u8 race_get_player_count(void);

void menu_open_driver_birth_date(u8 *arg0) {
    s32 n = race_get_player_count() - 1;
    s32 y;
    s32 m;
    s32 d;

    menu_set_active_pad(n - D_8009B588);
    save_get_profile_date(menu_get_edited_player(), &y, &m, &d);
    arg0[0x43] = 0;
    arg0[7] = 0;
    arg0[0x2F] = m - 1;
    arg0[0x1B] = d;
    switch (arg0[0x2F]) {
    case 3:
    case 5:
    case 8:
    case 10:
        arg0[0x42] = 0x1E;
        break;
    case 1:
        if (d & 3) {
            arg0[0x42] = 0x1C;
        } else {
            arg0[0x42] = 0x1D;
        }
        break;
    case 0:
    case 2:
    case 4:
    case 6:
    case 7:
    case 9:
    case 11:
        arg0[0x42] = 0x1F;
        break;
    }
}
