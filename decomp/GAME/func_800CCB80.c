/* race_clear_stage_results - Wipes the stage standings: all sixteen competitors in plain order with zero times at every timing point. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 n; u8 a[16]; u8 b[10][16]; u8 c[10][16]; u8 d[10][16]; s32 x[3]; s32 e[10][16]; } G;
extern G D_800E26EC;

void race_clear_stage_results(void) {
    s32 i, j;

    D_800E26EC.n = 16;
    for (i = 0; i < 16; i++) {
        D_800E26EC.a[i] = 0;
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 16; j++) {
            D_800E26EC.b[i][j] = j;
            D_800E26EC.c[i][j] = j;
            D_800E26EC.d[i][j] = j;
            D_800E26EC.e[i][j] = 0;
        }
    }
}

