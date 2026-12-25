/* race_reset_championship_standings - Clears the championship table for all 16 competitors: points, points of the last rally and rally wins. */
typedef int s32; typedef signed char s8;
typedef struct { s8 a[16]; s8 b[16]; s32 c[16]; s8 d[16]; s8 e[16]; } S;
extern S D_80050640;

void race_reset_championship_standings(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        D_80050640.a[i] = i;
        D_80050640.b[i] = i;
        D_80050640.c[i] = 0;
        D_80050640.d[i] = 0;
        D_80050640.e[i] = 0;
    }
}
