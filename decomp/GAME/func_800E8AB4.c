/* race_update_positions - Keeps the running order up to date: compares each car with the one in front and swaps them if it has gone further along the route. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 score; u8 p4[0x7D]; u8 pos; u8 p82[6]; } E;
extern s8 race_order_data[];
extern E D_800E9358[];
s32 race_get_tracked_car_count(void);

static inline s32 cmp(s32 a, s32 b) {
    s32 r = 0;
    if (race_get_net_progress(a) == race_get_net_progress(b)) {
        if (D_800E9358[a].score >= D_800E9358[b].score) r = -1;
    } else {
        if (race_get_net_progress(a) > race_get_net_progress(b)) r = 1;
        if (race_get_net_progress(a) < race_get_net_progress(b)) r = -1;
    }
    return r;
}

void race_update_positions(void) {
    s32 n = race_get_tracked_car_count();
    s32 i;
    s32 t;

    for (i = 1; i < n; i++) {
        s32 j = i - 1;
        if (cmp(race_order_data[i], race_order_data[j]) == 1) {
            D_800E9358[race_order_data[j]].pos++;
            D_800E9358[race_order_data[i]].pos--;
            t = race_order_data[i];
            race_order_data[i] = race_order_data[j];
            race_order_data[j] = t;
        }
    }
}
