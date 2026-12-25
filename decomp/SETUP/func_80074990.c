/* snd_reset_service_sound_base - Sets the number of the first menu sound to zero, just before the menu sounds of the service area are chosen. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8007D5E4;

s32 snd_reset_service_sound_base(void) {
    D_8007D5E4 = 0;
    return 1;
}
