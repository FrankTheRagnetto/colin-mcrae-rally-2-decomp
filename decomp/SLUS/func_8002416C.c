/* race_rebuild_standings - Sorts the championship by points and the rally by time from scratch and gives everyone a place again, after the numbers have been put back from the saved driver list. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_80050660[];
extern u8 D_800506E0[];

void race_rebuild_standings(void) {
    race_sort_ranking(D_80050660, D_80050660 - 0x20, 0, 0x10, 1);
    race_rank_championship_standings();
    race_sort_ranking(D_800506E0, D_800506E0 - 0x20, 1, 0x10, 1);
    race_rank_rally_standings();
}
