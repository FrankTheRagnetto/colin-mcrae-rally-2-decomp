/* race_assign_times_to_drivers - Hands the generated times to the drivers so the best placed gets the fastest time, then fills in who stood where at every earlier timing point. */
typedef signed char s8; typedef int s32;
typedef struct { s32 n; s8 p4[0x10]; s8 order[10][16]; s8 rank[10][16]; s8 id[10][16]; } Tab;
extern Tab D_800E26EC;
s32 race_get_final_split_number(void);

void race_assign_times_to_drivers(void) {
    s32 map[16];
    s32 i, j, k, a;

    k = race_get_final_split_number();
    for (i = 0; i < D_800E26EC.n; i++) {
        s32 b;
        a = D_800E26EC.id[k][i];
        b = D_800E26EC.order[k][i];
        map[a] = b;
        D_800E26EC.rank[k][b] = i;
    }
    for (i = D_800E26EC.n; i < 16; i++) {
        D_800E26EC.order[k][i] = i;
        D_800E26EC.rank[k][i] = i;
    }
    for (i = 1; i < k; i++) {
        for (j = 0; j < D_800E26EC.n; j++) {
            s32 b;
            a = D_800E26EC.id[i][j];
            b = map[a];
            D_800E26EC.order[i][j] = b;
            D_800E26EC.rank[i][b] = j;
        }
        for (j = D_800E26EC.n; j < 16; j++) {
            D_800E26EC.order[i][j] = j;
            D_800E26EC.rank[i][j] = j;
        }
    }
}
