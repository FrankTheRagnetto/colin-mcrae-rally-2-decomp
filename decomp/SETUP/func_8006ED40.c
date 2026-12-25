/* menu_get_page_fade_state - Tells whether a page of the service area is appearing, open, disappearing or hidden. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8007C1DC;

s32 menu_get_page_fade_state(s32 arg0) {
    return *((__typeof__(D_8007C1DC) *)((char *)&D_8007C1DC + (arg0 * 4)));
}
