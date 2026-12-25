/* race_reset_arcade_standings - Clears the arcade championship table for its six drivers: points, wins, times and the points of each of the three races. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 unk0[6]; u8 unk18[6][3]; s32 unk2C[6]; u8 unk44[6]; u8 unk4A[6]; u8 unk50[6]; u8 unk56[6]; } S;
extern S D_80050720;

void race_reset_arcade_standings(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        D_80050720.unk0[i] = 0;
        D_80050720.unk2C[i] = 0;
        D_80050720.unk56[i] = 0;
        D_80050720.unk44[i] = i;
        D_80050720.unk4A[i] = i;
        D_80050720.unk50[i] = i;
        for (j = 0; j < 3; j++) {
            D_80050720.unk18[i][j] = 0;
        }
    }
}
