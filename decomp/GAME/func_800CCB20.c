/* race_add_stage_times_to_overall - After a stage, adds each competitor's stage time to their running total and re-sorts the overall rally standings. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800E2700[];

void race_add_stage_times_to_overall(void) {
    s32 temp_v0;
    s32 temp_v1;

    temp_v0 = race_get_final_split_number();
    temp_v1 = temp_v0 * 0x10;
    race_add_stage_times_to_rally(temp_v1 + D_800E2700, temp_v1 + (D_800E2700 + 0x140), (temp_v0 << 6) + (D_800E2700 + 0x1EC));
}
