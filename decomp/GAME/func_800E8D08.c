/* race_get_split_time_at - Gives one car's time at the checkpoint that another car has just reached, so the gap between the two can be shown. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 unk0; s32 v[33]; } Row;
extern Row D_800E9358[];
extern s32 D_800E9688[][12][5];
u8 race_is_arcade(void);
s32 race_get_split_number(s32);
s32 race_get_last_checkpoint_lap(s32);
s32 race_get_last_checkpoint(s32);

s32 race_get_split_time_at(s32 arg0, s32 arg1) {
    s32 r;

    if (race_is_arcade() == 0) {
        s32 c = race_get_split_number(arg0);
        r = D_800E9358[arg1].v[c];
    } else {
        s32 a = race_get_last_checkpoint_lap(arg0);
        s32 b = race_get_last_checkpoint(arg0);
        r = D_800E9688[arg1][a][b];
    }
    return r;
}
