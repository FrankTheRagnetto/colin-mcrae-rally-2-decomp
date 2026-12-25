/* menu_set_sound_volume - Sets how loud the menu sounds are. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8005AD64;

void menu_set_sound_volume(s32 arg0) {
    D_8005AD64 = arg0;
}
