/* race_insert_split_time - Files a driver's time at a timing point and moves the slower drivers down one place in that point's ranking. */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct {
    s32 n;
    u8 pad4[0x10];
    s8 car[10][16];
    s8 pos[10][16];
    s8 slot[10][16];
    s8 cnt[12];
    s32 time[10][16];
} Rank;
extern Rank D_800E26EC;
extern s8 D_800E2B94[];
s32 race_time_from_hundredths(s32);
u8 race_get_current_turn(void);

void race_insert_split_time(s32 arg0, s32 arg1, s32 arg2) {
    s32 t, s, i, j, k;

    t = race_time_from_hundredths(arg1);
    if (arg0 < D_800E26EC.n) {
        s = D_800E2B94[race_get_current_turn()];
    } else {
        s = arg0;
    }
    D_800E26EC.time[arg2][s] = t;
    for (i = 0; i < 16; i++) {
        if (D_800E26EC.time[arg2][D_800E26EC.slot[arg2][i]] >= t || i == D_800E26EC.cnt[arg2]) {
            for (j = 15; j > i; j--) {
                D_800E26EC.slot[arg2][j] = D_800E26EC.slot[arg2][j - 1];
                k = D_800E26EC.car[arg2][j - 1];
                D_800E26EC.car[arg2][j] = k;
                D_800E26EC.pos[arg2][k]++;
            }
            D_800E26EC.slot[arg2][i] = s;
            D_800E26EC.car[arg2][i] = arg0;
            D_800E26EC.pos[arg2][arg0] = i;
            break;
        }
    }
    D_800E26EC.cnt[arg2]++;
}
