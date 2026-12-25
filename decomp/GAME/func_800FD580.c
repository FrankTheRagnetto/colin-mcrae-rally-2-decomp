/* race_remove_rival_from_rankings - Takes the chosen rival's ready-made times out of the ranking at every timing point, so the time it really drives can be entered instead. */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct { s8 p0[0x14]; s8 id[10][16]; s8 pos[10][16]; u8 val[10][16]; s8 n[10]; } Tab;
extern Tab D_800E26EC;
extern u8 D_800E2B94[];
s32 race_get_timing_point_count(void);

void race_remove_rival_from_rankings(s32 arg0, s32 arg1) {
    s32 n = race_get_timing_point_count();
    s32 i, k;

    for (i = 1; i <= n; i++) {
        s32 p = D_800E26EC.pos[i][arg1]; D_800E2B94[arg0] = D_800E26EC.val[i][p];
        for (k = p; k < D_800E26EC.n[i] - 1; k++) {
            D_800E26EC.val[i][k] = D_800E26EC.val[i][k + 1];
            D_800E26EC.id[i][k] = D_800E26EC.id[i][k + 1];
            D_800E26EC.pos[i][D_800E26EC.id[i][k]] = k;
        }
        D_800E26EC.n[i]--;
    }
}
