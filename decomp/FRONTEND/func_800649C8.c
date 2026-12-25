/* race_reset_setup - At first start, puts the race choices back to standard: first rally, first stage, three laps, and a fresh knockout table. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct {
    u8 p[0x66C];
    u32 a0 : 20, a20 : 5, a25 : 5, a30 : 2;
    u32 b0 : 2, b2 : 2, b4 : 4, b8 : 24;
    u32 c0 : 3, c3 : 29;
    u32 d0 : 3, d3 : 3, d6 : 3, d9 : 3, d12 : 4, d16 : 4, d20 : 12;
} S;
extern S D_8004FE54;

void race_reset_setup(void) {
    D_8004FE54.b0 = 0;
    D_8004FE54.a30 = 0;
    D_8004FE54.a20 = 0;
    D_8004FE54.b4 = 3;
    D_8004FE54.a25 = 0;
    D_8004FE54.d9 = 1;
    D_8004FE54.d3 = 1;
    D_8004FE54.d6 = 3;
    D_8004FE54.d0 = 4;
    D_8004FE54.d16 = 8;
    D_8004FE54.d12 = 0;
    D_8004FE54.c0 = 0;
}
