/* race_add_arcade_result - After an arcade race, gives each driver points for the finishing place, counts a win for the first, adds up the times and re-sorts the table; level on points, more wins goes ahead, and if still level the first player does. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 total[6]; s8 hist[6][3]; s32 time[6]; s8 order[6]; s8 pos[6]; s8 p50[6]; s8 wins[6]; } G;
extern G D_80050720;
u8 race_get_arcade_race(void);
s32 race_get_arcade_points_for_place(s32);
void race_sort_ranking(s32 *, s8 *, s32, s32, s32);

static __inline__ u8 better(s32 a, s32 b) {
    u8 r = D_80050720.wins[b] > D_80050720.wins[a];
    if (D_80050720.wins[b] == D_80050720.wins[a] && b == 0) r = 1;
    return r;
}

void race_add_arcade_result(s8 *arg0, s32 *arg1) {
    s32 i, j, k, a, b;
    s32 p;

    for (i = 0; i < 6; i++) {
        k = arg0[i];
        if (i == 0) {
            D_80050720.wins[k]++;
        }
        p = race_get_arcade_points_for_place(i);
        D_80050720.total[k] += p << 16;
        D_80050720.hist[k][race_get_arcade_race()] = p;
    }
    race_sort_ranking(D_80050720.total, D_80050720.order, 0, 6, 0);
    for (i = 0; i < 6; i++) {
        k = D_80050720.order[i];
        D_80050720.pos[k] = i;
    }
    for (i = 0; i < 6; i++) {
        D_80050720.time[i] += arg1[i];
    }
    for (i = 0; i < 6; i++) {
        for (j = i + 1; j < 6; j++) {
            a = D_80050720.order[i];
            b = D_80050720.order[j];
            if (D_80050720.total[a] != D_80050720.total[b]) {
                break;
            }
            if (better(a, b)) {
                D_80050720.pos[a] = j;
                D_80050720.pos[b] = i;
                D_80050720.order[i] = b;
                D_80050720.order[j] = a;
            }
        }
    }
}
