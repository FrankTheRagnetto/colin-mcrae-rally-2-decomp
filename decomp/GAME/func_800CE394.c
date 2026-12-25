/* gfx_apply_stage_light - Sets how strong the general light and the sun are for the stage, from its light file, time of day, weather and rally: heavier weather makes the sun faint and the light flat, night uses fixed low values. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s32 v[2]; } P2;
typedef struct { s32 f0, f4; u8 p8[0x28]; Col c; s32 f34; Col d; u8 p3C[0x12]; s8 tag[6]; s32 amb, dif; } Light;
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
u8 race_get_game_mode(void);
u32 *track_get_stage_weather(u8);
u16 track_get_start_time_of_day(void);
u8 track_get_rally(void);
u8 track_get_stage(void);
u8 race_get_arcade_level(void);
u8 race_get_arcade_race(void);
void gfx_set_sun_share(s32);
void gfx_set_ambient_level(s32);
void gfx_set_night_light(void);
void gfx_set_sun_brightness(s32);
#define LUM(c) (((c).r * 31 + (c).g * 52 + (c).b * 17) / 100)
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define SCALE(v, k) { s32 t = math_mul_fixed((v) << 16, k) >> 16; if (t > 255) t = 255; v = t; }
#define PUT(d, v) if (v < 256) d = v; else d = 255

void gfx_apply_stage_light(Light *arg0, Light *arg1) {
    if (arg0->tag[0] == 'P' && arg0->tag[1] == 'S' && arg0->tag[2] == 'X') {
        if (track_get_start_time_of_day() >= 0x834) {
            gfx_set_night_light();
        } else {
            P2 a = (P2){ { arg0->amb, arg1->amb } };
            P2 b = (P2){ { arg0->dif, arg1->dif } };
            u32 *t;
            s32 i, n, k;
            u8 night = 0;

            n = race_get_arcade_level() * 3 + race_get_arcade_race();
            if (race_get_game_mode() == 5 || race_get_game_mode() == 6 || race_get_game_mode() == 7) {
                night = 1;
            }
            t = track_get_stage_weather(track_get_stage());
            for (i = 0; i < 2; i++) {
                if (night && n == 1) {
                    b.v[i] = math_mul_fixed(b.v[i], 0xC000);
                    a.v[i] = math_mul_fixed(a.v[i], 0xC000);
                } else if (track_get_rally() == 3) {
                    b.v[i] = math_mul_fixed(b.v[i], 0x8000);
                } else if ((night && (n == 0 || n == 2)) || track_get_rally() == 6 || track_get_rally() == 1) {
                    if (t[i] < 3) {
                        b.v[i] = math_mul_fixed(b.v[i], 0xCCCC);
                    }
                }
                if (t[i] >= 2) {
                    b.v[i] = 0x1999;
                    a.v[i] = 0xCCCC;
                }
            }
            gfx_set_sun_share(b.v[0]);
            gfx_set_ambient_level(a.v[0]);
            gfx_set_sun_brightness(b.v[0]);
            k = math_div_fixed(a.v[1], a.v[0]);
            SCALE(arg1->c.r, k);
            SCALE(arg1->c.g, k);
            SCALE(arg1->c.b, k);
        }
    } else {
        Col p = arg0->d;
        Col q = arg1->d;
        Col r = arg0->c;
        Col s = arg1->c;
        s32 l1, l2, l3, l4, amb, dif, max, sum, d;
        s32 m, lim;
        s32 r1, g1, b1, r2, g2, b2;

        l1 = LUM(r);
        l2 = LUM(s);
        l3 = LUM(p);
        l4 = LUM(q);
        if (l2 < l1) {
            amb = (l1 << 16) / 255;
            dif = (((l3 + l4) / 2 - l1) << 16) / 255;
            max = r.g < r.r ? r.r : r.g; m = r.b;
        } else {
            amb = (l2 << 16) / 255;
            dif = (((l3 + l4) / 2 - l2) << 16) / 255;
            max = s.g < s.r ? s.r : s.g; m = s.b;
        }
        if (m < max) {
            m = max;
        }
        max = m;
        amb += 0x666;
        dif = math_mul_fixed(dif, 0x12666);
        sum = amb + dif;
        lim = 0xE666;
        if (sum > lim) {
            amb = (amb + lim) - sum;
            if (amb < 0) {
                amb = 0;
            }
        }
        gfx_set_ambient_level(amb);
        gfx_set_sun_share(dif);
        gfx_set_sun_brightness(dif);
        r1 = r.r * 255 / max;
        g1 = r.g * 255 / max;
        b1 = r.b * 255 / max;
        r2 = s.r * 255 / max;
        g2 = s.g * 255 / max;
        b2 = s.b * 255 / max;
        PUT(arg0->c.r, r1);
        PUT(arg0->c.g, g1);
        PUT(arg0->c.b, b1);
        PUT(arg1->c.r, r2);
        PUT(arg1->c.g, g2);
        PUT(arg1->c.b, b2);
        arg0->f4 += 0x210000;
    }
}
