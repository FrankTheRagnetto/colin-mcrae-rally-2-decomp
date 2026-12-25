/* menu_open_knockout_level - Opens the choice of how good the computer drivers are in the knock-out challenge, with the cursor on the level now set. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_open_knockout_level(void *arg0) {
    M2C_FIELD(arg0, s8 *, 7) = race_get_knockout_computer_level();
}
