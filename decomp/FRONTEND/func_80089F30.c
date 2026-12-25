/* menu_get_challenge_settings_page - Gives access to the page with the knock-out challenge settings: strength of the computer drivers (or none), number of rounds, and which rally supplies the special stage. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800A13CC;

M2C_UNK *menu_get_challenge_settings_page(void) {
    return &D_800A13CC;
}
