/* race_sum_rival_split_times - Adds up the rivals' section times so that each timing point holds the total time since the start. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad[0x200]; s32 t[1][16]; } G;
extern G D_800E26EC;
s32 race_get_final_split_number(void);

void race_sum_rival_split_times(s32 *arg0) {
    s32 n = race_get_final_split_number();
    s32 i, j, k;

    for (i = 0; i <= n; i++) {
        for (j = 0; j < 16; j++) {
            D_800E26EC.t[i][j] = 0;
        }
    }
    k = 0;
    for (i = 1; i <= n; i++) {
        for (j = 0; j < 16; j++) {
            D_800E26EC.t[i][j] = D_800E26EC.t[i - 1][j] + arg0[k++];
        }
    }
}
