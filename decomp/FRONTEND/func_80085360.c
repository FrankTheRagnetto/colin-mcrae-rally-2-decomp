/* menu_get_arcade_records_strip - Hands back the sliding row of race groups on the arcade records pages. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8009B330;

M2C_UNK *menu_get_arcade_records_strip(void) {
    return &D_8009B330;
}
