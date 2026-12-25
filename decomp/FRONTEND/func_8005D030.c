/* menu_get_selected_controller - Tells which controller is being set up. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80090980;

s32 menu_get_selected_controller(void) {
    return D_80090980;
}
