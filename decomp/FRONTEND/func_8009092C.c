/* menu_get_arcade_track_details - Finds the details of an arcade track for the choice screen, which takes from them the length, as a whole number and a decimal. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80098D64;

void *menu_get_arcade_track_details(s32 arg0) {
    return (__typeof__(D_80098D64) *)((char *)(__typeof__(D_80098D64) *)((char *)&D_80098D64 + (arg0 * 0x24)));
}
