/* trk_make_weather_forecast - Invents the weather forecast for four stages: it looks at the chances around the weather really drawn, with a random margin of up to 20 points each way, so the forecast can be wrong. */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct { s8 a, b; } Pair;
typedef struct { u8 pad[0x5E0]; s32 pick[4][4]; } Save;
extern Save D_8004FE54;
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
s32 rand(void);

static inline s32 rnd(void) {
    return rand() % 20;
}
static inline s32 mn(s32 a, s32 b) { return a - b; }
static inline s32 pl(s32 a, s32 b) { return a + b; }

void trk_make_weather_forecast(s32 arg0, s32 *arg1, Pair *arg2) {
    s32 best[4];
    s32 cnt[9];
    s32 i, j, lo, hi, n, max, who, *p, *p2, r, k;
    Save *q, *q2;
    s32 two, m, z;

    for (j = 0; j < 4; j++) {
        for (i = 0; i < 9; i++) {
            cnt[i] = 0;
        }
        r = rand(); hi = arg2[j].b; hi = hi - 1; lo = hi - r % 20;
        k = rand(); hi = arg2[j].b; hi = hi + 1; hi += k % 20;
        if (lo < 0) {
            lo = 0;
        } else if (hi > 100) {
            hi = 100;
        }
        n = 0;
        for (i = lo; i < hi; i++) {
            cnt[arg1[i / 10]]++;
            n++;
        }
        max = -100;
        who = -1;
        for (i = 0; i < 9; i++) {
            cnt[i] = math_mul_fixed(0x640000, math_div_fixed(cnt[i] << 16, n << 16)) >> 16;
            if (cnt[i] > max) {
                max = cnt[i];
                who = i;
            }
        }
        best[j] = who;
    }
    j = 0;
    two = 2;
    p2 = best;
    q = &D_8004FE54;
    q = (Save *)((u8 *)q + arg0 * 16);
    for (; j < 4; j++, p2++) {
        if (arg0 == two && j >= 2) {
            q->pick[0][j] = 0;
        } else {
            q->pick[0][j] = *p2;
        }
    }
}
