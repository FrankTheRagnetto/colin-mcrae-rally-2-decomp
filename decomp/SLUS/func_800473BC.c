/* menu_set_sounds_enabled - Switches the automatic menu sounds on or off. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_8004BC80;

void menu_set_sounds_enabled(s8 arg0) {
    D_8004BC80 = arg0;
}
