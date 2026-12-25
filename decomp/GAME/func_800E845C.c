/* race_estimate_unfinished_times - When the race is over, puts the cars still driving into the finishing order and invents a finish time for each from how much of the route it had covered. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s8 order[0x2FA]; s8 a[6]; s8 b[6]; s8 n; } O;
typedef struct { s32 best; s32 p; s32 t[6]; s8 q[2]; s8 done[6]; } T;
extern s32 D_800DA3B8;
extern T D_800DA3DC;
extern O race_order_data;
s32 race_get_tracked_car_count(void);
s32 trk_get_route_point_count(void);
u8 race_get_lap_count(void);
u16 race_get_best_progress(s32);
s32 math_div_fixed(s32, s32);
s32 math_mul_fixed(s32, s32);
s32 race_time_from_hundredths(s32);
s32 race_time_to_hundredths(s32);
u8 race_is_head_to_head_stage(void);

void race_estimate_unfinished_times(void) {
    s32 n, cnt, i, j, k, prev, t, spd, len, s;
    u8 found;

    cnt = race_get_tracked_car_count();
    n = race_order_data.n;
    s = trk_get_route_point_count();
    len = (s * race_get_lap_count()) << 16;
    prev = 0;
    while (n < cnt) {
        for (i = 0; i < cnt; i++) {
            found = 0;
            for (j = 0; j < n; j++) {
                if (race_order_data.order[i] == race_order_data.a[j]) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                k = race_order_data.order[i];
                race_order_data.a[n] = k;
                race_order_data.b[k] = n;
                n++;
                D_800DA3DC.done[k] = 1;
                t = math_div_fixed(race_get_best_progress(k) << 16, len);
                if (t > 0) {
                    spd = race_time_from_hundredths(D_800DA3DC.best);
                    D_800DA3DC.t[k] = race_time_to_hundredths(math_mul_fixed(math_div_fixed(0x10000, t), spd));
                } else {
                    D_800DA3DC.t[k] = D_800DA3DC.best * 2;
                }
                if (race_is_head_to_head_stage()) {
                    D_800DA3B8 = D_800DA3DC.t[k];
                }
                if (prev != 0 && prev == t) {
                    D_800DA3DC.t[k]++;
                }
                prev = t;
            }
        }
    }
}
