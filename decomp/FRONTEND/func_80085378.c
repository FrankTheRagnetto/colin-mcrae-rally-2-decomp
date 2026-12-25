/* menu_get_stage_followup_strip - Hands back the sliding row of choices on the page that can follow the stage choice. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8009B48C;

M2C_UNK *menu_get_stage_followup_strip(void) {
    return &D_8009B48C;
}
