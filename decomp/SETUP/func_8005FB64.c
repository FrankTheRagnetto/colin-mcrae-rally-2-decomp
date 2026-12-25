/* race_generate_rally_weather - When a new rally starts, draws by chance the weather at the start and end of every stage, keeping spells of the same weather and limiting sudden jumps, then makes the forecast and the temperatures. */
typedef signed char s8; typedef unsigned char u8; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct {
    u8 pad0[0x53C]; s32 def; union { s32 w[20][2]; s32 r[5][8]; s32 q[5][4][2]; s32 f[40]; } u; s32 res[20]; s8 ta[20], tb[20]; u8 on; u8 pad659[0x13];
    u32 low : 20; u32 stage : 5; u32 hi : 7;
} Cup;
extern Cup D_8004FE54;
extern s32 D_800493B0[][3][10];
extern u8 D_8005AF2C[];
extern u8 D_80074D28[], D_80074D34[], D_80074D40[];
s32 math_mul_fixed(s32, s32);
u8 race_get_game_mode(void);
u8 race_is_taking_turns(void);
u16 trk_get_stage_hour(s32, s32, u8);
u8 race_get_view_count(void);
u8 race_is_time_trial(void);
void puts(u8 *);
s32 rand(void);
void race_forecast_weather(s32, s32 *, s8 *);
void race_set_stage_temperatures(s32);
#define TAB D_800493B0[D_8004FE54.stage][j]
#define ABS(v) ((v) < 0 ? -(v) : (v))


void race_generate_rally_weather(void) {
    s32 cls[8];
    s8 tm[16];
    u8 same;
    s32 i, j, run, cur, old, r, a, b, d, lim;
    s8 p;
    s32 k, n, m, v;


    u8 hi;

    if (race_get_game_mode() == 2 && D_8004FE54.on != 0) {
        puts(D_8005AF2C);
        v = D_8004FE54.def;
        for (n = 0; n < 20; n++) {
            D_8004FE54.u.w[n][0] = v;
            D_8004FE54.u.w[n][1] = v;
            D_8004FE54.res[n] = v;
            D_8004FE54.ta[n] = 0;
            D_8004FE54.tb[n] = 0;
        }
        race_set_stage_temperatures(0);
        race_set_stage_temperatures(1);
        race_set_stage_temperatures(2);
        return;
    }
    same = 0;
    if (race_get_view_count() >= 2) same = race_is_taking_turns() == 0;
    for (j = 0; j < 3; j++) {
        run = 0;
        for (i = 0; i < 8; i++) {
            if (race_is_time_trial()) {
                cls[i] = TAB[0];
                tm[i] = 0;
            } else {
                if (run > 0) {
                    run--;
                } else {
                    old = cur;
                    r = math_mul_fixed((rand() & 0x7FFF) * 2, 0xA0000);
                    cur = TAB[r >> 16];
                    p = math_mul_fixed(0xA0000, r) >> 16;
                    if (i > 0) {
                        a = old;
                        hi = 0;
                        if (a >= 6) {
                            a -= 3;
                            hi = 1;
                        }
                        b = cur;
                        if (b >= 6) {
                            b -= 3;
                            hi = 1;
                        }
                        d = b - a;
                        lim = D_80074D40[old];
                        if (__builtin_abs(d) > lim) { 
                            if (d > 0) d = lim;
                            else d = -lim;
                        }
                        b = a + d;
                        if (b >= 3 && hi) b += 3;
                        if (cur != b) {
                            cur = b;
                            p = -1;
                            for (k = 0; k < 10; k++) {
                                if (TAB[k] >= b) {
                                    p = k;
                                    break;
                                }
                            }
                            p = p * 10 + rand() % 10;
                        }
                    }
                    run = (rand() % (D_80074D28[cur] + 1) + D_80074D34[cur]) * 2;
                    if (i != 0) run++;
                }
                if (j == 2 && i >= 4) {
                    cls[i] = 0;
                    tm[i] = 0;
                } else {
                    cls[i] = cur;
                    tm[i] = p;
                }
            }
        }
        for (i = 0, n = j * 4; i < 8; n++, i += 2) {
            D_8004FE54.u.w[n][0] = cls[i];
            if (same) D_8004FE54.u.w[n][1] = cls[i];
            else D_8004FE54.u.w[n][1] = cls[i + 1];
        }
        race_forecast_weather(j, TAB, tm);
        race_set_stage_temperatures(j);
    }
    for (i = 0; i < 11; i++) {
        if (trk_get_stage_hour(D_8004FE54.stage, i, 0) >= 0x834) {
            D_8004FE54.u.w[i][0] = 2;
            D_8004FE54.u.w[i][1] = 2;
            D_8004FE54.res[i] = 2;
        }
    }
    for (m = 0; m < 11; m++) {
        D_8004FE54.ta[m] = 0;
        D_8004FE54.tb[m] = 0;
    }
}
