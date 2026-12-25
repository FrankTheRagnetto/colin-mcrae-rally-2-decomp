/* menu_service_reset_main - Puts the service area's menu back on its first choice and clears its page changes, timers and warnings, ready for the next player. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_8007C207;

void menu_service_reset_main(void) {
    D_8007C207 = 0;
    menu_reset_service_area();
}
