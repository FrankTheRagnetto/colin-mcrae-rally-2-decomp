/* race_get_leader_split_time - Gives the time of the first car through the checkpoint this car has just passed, so the screen can show the gap to the leader. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 f0; s32 v[33]; } Row;
typedef struct { u8 p[0x72]; union { s8 a[1][6]; s8 b[1][9][6]; } u; } T;
extern T race_order_data;
extern Row D_800E9358[];
extern s32 D_800E9688[][12][5];
u8 race_is_arcade(void);
s32 race_get_last_checkpoint_lap(s32);
s32 race_get_last_checkpoint(s32);
s32 race_get_split_number(s32);

s32 race_get_leader_split_time(s32 arg0) {
    s32 a, b, i, r;

    if (!race_is_arcade()) {
        b = race_get_split_number(arg0);
        i = race_order_data.u.a[b][0];
        r = D_800E9358[i].v[b];
    } else {
        a = race_get_last_checkpoint_lap(arg0);
        b = race_get_last_checkpoint(arg0);
        i = race_order_data.u.b[a][b][0];
        r = D_800E9688[i][a][b];
    }
    return r;
}
