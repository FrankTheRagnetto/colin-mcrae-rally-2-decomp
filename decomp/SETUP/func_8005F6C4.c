/* race_forecast_weather - Makes the weather forecast for the four stages of a rally day: looks at the chances around the real weather, blurred by a random margin of up to 20 points each side, and keeps the likeliest, so it can be wrong. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s8 a, b; } Pair;
typedef struct { u8 pad0[0x5E0]; s32 pick[4]; } Save;
extern s32 D_8004FE54[][4];
s32 rand(void);
s32 math_div_fixed(s32, s32);
s32 math_mul_fixed(s32, s32);

void race_forecast_weather(s32 arg0, s32 *arg1, Pair *arg2) {
    s32 best[4];
    s32 hist[9];
    s32 i, j, lo, hi, n, max, top;
    Save *p;
    s32 *b; s32 k;
 s32 (*base)[4];

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 9; j++) {
            hist[j] = 0;
        }
        {
            s32 r = rand();
            hi = arg2[i].b;
            hi--;
            lo = hi - r % 20;
        }
        {
            s32 r = rand();
            hi = arg2[i].b;
            hi++;
            hi += r % 20;
        }
        if (lo < 0) {
            lo = 0;
        } else if (hi > 100) {
            hi = 100;
        }
        n = 0;
        for (j = lo; j < hi; j++) {
            hist[arg1[j / 10]]++;
            n++;
        }
        max = -100;
        top = -1;
        for (j = 0; j < 9; j++) {
            hist[j] = math_mul_fixed(0x640000, math_div_fixed(hist[j] << 16, n << 16)) >> 16;
            if (hist[j] > max) {
                max = hist[j];
                top = j;
            }
        }
        best[i] = top;
    }
    i = 0; k = 2;
    base = D_8004FE54;
    p = (Save *)((arg0 << 4) + (u32)base);
    b = best;
    for (; i < 4; i++, b++) { if (arg0 == k && i >= 2) { p->pick[i] = 0; } else { p->pick[i] = *b; } }
}
