/* sony_mdec_get_status_intro - Reads the current state of the console's video unpacking chip; nothing in the game was found using it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 *D_8005C31C;

s32 sony_mdec_get_status_intro(void) {
    return *D_8005C31C;
}
