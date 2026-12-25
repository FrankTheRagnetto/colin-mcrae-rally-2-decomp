/* race_setup_competitors - Sets how many of the 16 competitors are computer drivers and gives the players the last numbers in the list, 15 downwards. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 n; u8 a[16]; u8 b[10][16]; u8 c[10][16]; u8 d[10][16]; u8 x[12]; s32 e[10][16]; } G;
extern G D_800E26EC;
s32 race_get_timing_point_count(void);

void race_setup_competitors(s32 arg0) {
    s32 i;

    D_800E26EC.n = 16 - arg0;
    for (i = 0; i < arg0; i++) {
        D_800E26EC.a[i] = 15 - i;
    }
    for (i = 1; i <= race_get_timing_point_count(); i++) {
        D_800E26EC.x[i] = D_800E26EC.n;
    }
}

