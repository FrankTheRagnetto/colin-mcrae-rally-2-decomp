/* race_rank_championship_standings - Works out each competitor's place in the championship from the sorted order; level on points, more rally wins goes ahead, and if still level a human goes ahead of a computer driver. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s8 pos[16]; s8 rank[16]; s32 time[16]; s8 f60[16]; s8 f70[16]; } Tab;
extern Tab D_80050640;
u8 race_get_player_count(void);

void race_rank_championship_standings(void) {
    s32 i, j;
    s32 a, b;
    u8 swap;

    for (i = 0; i < 16; i++) {
        D_80050640.rank[D_80050640.pos[i]] = i;
    }
    for (i = 0; i < 16; i++) {
        for (j = i + 1; j < 16; j++) {
            a = D_80050640.pos[i];
            b = D_80050640.pos[j];
            if (D_80050640.time[a] != D_80050640.time[b]) {
                break;
            }
            swap = D_80050640.f70[b] > D_80050640.f70[a];
            if (D_80050640.f70[b] == D_80050640.f70[a]) {
                if (16 - b <= race_get_player_count() && 16 - a > race_get_player_count()) {
                    swap = 1;
                }
            }
            if (swap) {
                D_80050640.rank[a] = j;
                D_80050640.rank[b] = i;
                D_80050640.pos[i] = b;
                D_80050640.pos[j] = a;
            }
        }
    }
}
