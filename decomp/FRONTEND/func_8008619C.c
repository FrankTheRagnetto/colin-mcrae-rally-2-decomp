/* menu_leave_cheats_page - Goes back to the page before when the player confirms a line of the bonus cheats page. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_leave_cheats_page(void *arg0) {
    menu_request_page(M2C_FIELD(arg0, s32 *, 8));
}
