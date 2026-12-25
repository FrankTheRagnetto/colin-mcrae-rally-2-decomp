/* race_add_stage_times_to_rally - Adds each competitor's time on the stage just driven to the rally total, then sorts everyone from fastest to slowest and gives out the places. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800506C0;
extern u8 D_800506E0;

void race_add_stage_times_to_rally(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a3;
    void *temp_a0;

    var_a3 = 0;
    do {
        temp_a0 = (__typeof__(D_800506C0) *)((char *)&D_800506C0 + (*(s8 *)(arg0 + var_a3) * 4));
        temp_v1 = M2C_FIELD(temp_a0, s32 *, 0x20);
        temp_v0 = *(s32 *)((*(s8 *)(arg1 + var_a3) * 4) + arg2);
        var_a3 += 1;
        M2C_FIELD(temp_a0, s32 *, 0x20) = (s32) (temp_v1 + temp_v0);
    } while (var_a3 < 0x10);
    race_sort_ranking(&D_800506E0, &D_800506E0 - 0x20, 1, 0x10, 0);
    race_rank_rally_standings();
}
