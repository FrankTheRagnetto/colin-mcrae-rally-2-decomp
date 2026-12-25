/* race_add_rally_points - At the end of a championship rally, turns the overall order into championship points for the best placed, counts a rally win for the winner and re-sorts the championship; drivers with the same time get the same points. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 p[0x20]; s32 t[16]; s8 b[16]; u8 c[16]; } A;
typedef struct { s8 idx[32]; s32 t[16]; } B;
extern A D_80050640;
extern s32 D_80050660[];
extern B D_800506C0;
s32 track_get_rally(void);
s32 race_points_for_rally_place(s32);
void race_sort_ranking(s32 *, A *, s32, s32, s32);
void race_rank_championship_standings(void);

void race_add_rally_points(void) {
    s32 i, c, rank, n;

    track_get_rally();
    for (i = 0; i < 16; i++) {
        D_80050640.b[i] = 0;
    }
    for (i = 0, rank = 0; rank < 5; i++) {
        c = D_800506C0.idx[i];
        if (i > 0 && D_800506C0.t[c] > D_800506C0.t[D_800506C0.idx[i - 1]]) {
            rank = i;
        }
        n = race_points_for_rally_place(rank);
        if (rank == 0) {
            D_80050640.c[c]++;
        }
        D_80050640.b[c] = n;
        D_80050640.t[c] += n << 16;
    }
    race_sort_ranking(D_80050660, (A *)(D_80050660 - 8), 0, 16, 0);
    race_rank_championship_standings();
}
