/* race_get_knockout_planned_times - Looks up the ready-made finish times of two computer drivers, used to decide a knockout match nobody drives. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 p[0xB4]; s8 a[10][16]; s8 b[10][16]; u8 q[12]; s32 c[10][16]; } G;
extern G D_800E26EC;
u8 race_get_player_count(void);
s32 race_time_to_hundredths(s32);
s32 race_get_final_split_number(void);

void race_get_knockout_planned_times(s32 arg0, s32 arg1, s32 *arg2, s32 *arg3) {
    s32 n = race_get_final_split_number();
    s32 a;

    arg0 -= race_get_player_count();
    arg1 -= race_get_player_count();
    a = D_800E26EC.a[n][arg0];
    *arg2 = race_time_to_hundredths(D_800E26EC.c[n][D_800E26EC.b[n][a]]);
    a = D_800E26EC.a[n][arg1];
    *arg3 = race_time_to_hundredths(D_800E26EC.c[n][D_800E26EC.b[n][a]]);
}
