/* trk_generate_rally_weather - Draws at random the weather at the start and end of every stage from the rally's own table, letting it change only gradually, then makes the forecast and temperatures. Stages from nine at night always get one kind. */
typedef signed char s8; typedef unsigned char u8; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s8 a, b; } Pair;
typedef struct { s32 a, b; } P2;
typedef struct {
    u8 p0[0x53C]; s32 def; P2 v[5][4]; s32 pick[5][4]; s8 a630[20]; s8 a644[20]; u8 f658; u8 p659[0x13];
    u32 b0 : 20; u32 country : 5; u32 b25 : 7;
} Save;
extern s32 D_800493B0[][3][10];
extern Save D_8004FE54;
extern s8 D_8005B118[];
extern u8 D_80090DC4[];
extern u8 D_80090DD0[];
extern u8 D_80090DDC[];
s32 math_mul_fixed(s32, s32);
u8 race_get_game_mode(void);
u8 race_is_taking_turns(void);
u16 trk_get_stage_hour(s32, s32, u8);
u8 race_get_view_count(void);
u8 race_is_time_trial(void);
void puts(s8 *);
s32 rand(void);
void trk_make_weather_forecast(s32, s32 *, Pair *);
void trk_compute_stage_temperatures(s32);

void trk_generate_rally_weather(void) {
    s32 t[8]; s32 j;
    s8 p[10];
    s32 i, seg, cnt, type, old, r, a, b, d, lim, k, n, m;
    s8 pct; Save *q; s32 def, *tp;
    u8 one, wet;

    if (race_get_game_mode() == 2 && D_8004FE54.f658 != 0) {
        puts(D_8005B118);
        def = D_8004FE54.def;
        for (n = 0; n < 20; n++) {
            D_8004FE54.v[0][n].a = def;
            D_8004FE54.v[0][n].b = def;
            D_8004FE54.pick[0][n] = def;
            D_8004FE54.a630[n] = 0;
            D_8004FE54.a644[n] = 0;
        }
        trk_compute_stage_temperatures(0);
        trk_compute_stage_temperatures(1);
        trk_compute_stage_temperatures(2);
    } else {
        one = 0;
        if (race_get_view_count() >= 2) {
            one = race_is_taking_turns() == 0;
        }
        for (seg = 0; seg < 3; seg++) {
            cnt = 0;
            for (i = 0; i < 8; i++) {
                if (race_is_time_trial()) {
                    t[i] = D_800493B0[D_8004FE54.country][seg][0];
                    p[i] = 0;
                } else {
                    if (cnt > 0) {
                        cnt--;
                    } else {
                        old = type;
                        r = math_mul_fixed((rand() & 0x7FFF) * 2, 0xA0000);
                        type = D_800493B0[D_8004FE54.country][seg][r >> 16];
                        pct = math_mul_fixed(0xA0000, r) >> 16;
                        if (i > 0) {
                            a = old;
                            wet = 0;
                            if (a >= 6) {
                                a -= 3;
                                wet = 1;
                            }
                            b = type;
                            if (b >= 6) {
                                b -= 3;
                                wet = 1;
                            }
                            d = b - a;
                            lim = D_80090DDC[old];
                            if (__builtin_abs(d) > lim) {
                                if (d > 0) {
                                    d = lim;
                                } else {
                                    d = -lim;
                                }
                            }
                            b = a + d;
                            if (b >= 3 && wet) {
                                b += 3;
                            }
                            if (type != b) {
                                type = b;
                                pct = -1;
                                for (k = 0; k < 10; k++) {
                                    if (D_800493B0[D_8004FE54.country][seg][k] >= b) {
                                        pct = k;
                                        break;
                                    }
                                }
                                pct = pct * 10 + rand() % 10;
                            }
                        }
                        cnt = (rand() % (D_80090DC4[type] + 1) + D_80090DD0[type]) * 2;
                        if (i != 0) {
                            cnt++;
                        }
                    }
                    if (seg == 2 && i >= 4) {
                        t[i] = 0;
                        p[i] = 0;
                    } else {
                        t[i] = type;
                        p[i] = pct;
                    }
                }
            }
            q = (Save *)((P2 *)&D_8004FE54 + seg * 4);
            for (i = 0, j = 0; i < 8; j++, i += 2) {
                q->v[0][j].a = t[i];
                if (one) {
                    q->v[0][j].b = t[i];
                } else {
                    q->v[0][j].b = t[i + 1];
                }
            }
            trk_make_weather_forecast(seg, D_800493B0[D_8004FE54.country][seg], (Pair *)p);
            trk_compute_stage_temperatures(seg);
        }
        for (i = 0; i < 11; i++) {
            if (trk_get_stage_hour(D_8004FE54.country, i, 0) >= 0x834) {
                D_8004FE54.v[0][i].a = 2;
                D_8004FE54.v[0][i].b = 2;
                D_8004FE54.pick[0][i] = 2;
            }
        }
        for (m = 0; m < 11; m++) {
            D_8004FE54.a630[m] = 0;
            D_8004FE54.a644[m] = 0;
        }
    }
}
