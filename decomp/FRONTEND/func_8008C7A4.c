/* menu_get_arcade_trial_track_page - Hands over the list of eight tracks for the arcade time trial. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800A3808;

M2C_UNK *menu_get_arcade_trial_track_page(void) {
    return &D_800A3808;
}
