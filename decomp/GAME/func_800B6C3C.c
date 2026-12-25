/* hud_draw_nearby_rankings - In a rally, draws three lines of the ranking at the last timing point: place, driver and time, with the player's own line in another colour. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad0[4]; s16 w, h; u8 pad8[0x30]; u8 x38[4]; } Scr;
typedef struct { s32 x0, x4, x8; u8 padC[0x3C]; } Info;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B908[];
extern u8 D_8005B90C[];
extern u8 D_8005B910[];
extern u8 D_8005B91A[];
extern u8 D_800D7214[];
extern u8 D_800D7218[];
extern u8 D_800D721C[];
extern Info D_800E1200[];
extern s32 D_800E1480[][3];
s32 math_div_fixed(s32, s32);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
s32 text_measure_width(s32, u8 *);
u8 race_get_game_mode(void);
u8 race_is_taking_turns(void);
u8 gfx_is_split_stacked(void);
u8 race_is_knockout_human_duel(void);
u8 race_get_view_count(void);
void sprintf(u8 *, u8 *, s32);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
u8 race_is_paused(void);
u8 menu_is_race_display_open(s32);
void race_get_ranked_driver_name(s32, s32, s32, s32);
void hud_draw_time(s32, s32, s32, s32, s32, u8 *, s32, s32, s32);
u8 race_has_rally_rival_times(void);
s32 race_get_competitor_at_split(s32, s32);
s32 race_get_split_time_by_place(s32, s32);

#define FRAC(v, f) (((v) * (f)) >> 16)

static inline u8 split(void) {
    if (race_get_view_count() < 2 || race_is_taking_turns() || race_get_game_mode() == 4) {
        if (!race_is_knockout_human_duel()) {
            return 0;
        }
    }
    return 1;
}

void hud_draw_nearby_rankings(s32 arg0, Rect *arg1) {
    u8 buf[8];
    Rect r;
    s32 i, y, dy, t, v, k;
    u8 font = 0;
    u8 *p = D_8005B91A;

    if (D_800E1480[arg0][0] == -1 && !menu_is_race_display_open(arg0) && !race_is_paused()) {
        return;
    }
    if (split() && !gfx_is_split_stacked()) {
        r.y = arg1->y + FRAC(D_80049A00->h, 0x1000);
        dy = FRAC(D_80049A00->h, 0x1B32) - 2;
        y = arg1->y + dy;
        for (i = 0; i < 3; i++) {
            r.x = arg1->x + FRAC(D_80049A00->w, 0xC00);
            r.w = FRAC(D_80049A00->w, 0x3333);
            r.h = FRAC(D_80049A00->h, 0xCCC) - 2;
            if (D_800E1480[arg0][i] == D_800E1200[arg0].x4) {
                gfx_draw_color_box(D_80049A00->x38, &r, D_800D721C, 0);
            } else {
                gfx_draw_color_box(D_80049A00->x38, &r, D_800D7218, 0);
            }
            if (D_800E1480[arg0][i] != -1) {
                if (race_has_rally_rival_times()) {
                    v = race_get_competitor_at_split(D_800E1480[arg0][i], D_800E1200[arg0].x8);
                } else {
                    v = 15;
                }
                if (v != -1) {
                    sprintf(buf, D_8005B908, D_800E1480[arg0][i] + 1);
                    text_draw_string(font, buf, arg1->x + FRAC(D_80049A00->w, 0xF95), y, D_800D7214, 0x12);
                    if (race_has_rally_rival_times()) {
                        race_get_ranked_driver_name(D_800E1480[arg0][i], D_800E1200[arg0].x8, 1, 1);
                        text_draw_string(font, D_80054B6C, arg1->x + FRAC(D_80049A00->w, 0x132A), y, D_800D7214, 0x11);
                        t = race_get_split_time_by_place(D_800E1480[arg0][i], D_800E1200[arg0].x8);
                    } else {
                        text_draw_string(font, D_8005B90C, arg1->x + FRAC(D_80049A00->w, 0x132A), y, D_800D7214, 0x11);
                        t = 3000;
                    }
                    {
                        s32 px = math_div_fixed(arg1->x << 16, D_80049A00->w << 16) + 0x3D69;
                        s32 py = math_div_fixed(y + 2, D_80049A00->h);
                        k = p[0];

                        hud_draw_time(t, k, k, px, py, D_800D7214, 0x14, 0, 0);
                    }
                }
            }
            r.y += r.h;
            y += r.h;
        }
    } else {
        r.y = arg1->y + FRAC(D_80049A00->h, 0x1000);
        dy = FRAC(D_80049A00->h, 0x1B32) - 2;
        y = arg1->y + dy;
        for (i = 0; i < 3; i++) {
            r.x = arg1->x + FRAC(D_80049A00->w, 0xC00);
            r.w = FRAC(D_80049A00->w, 0x47AE);
            r.h = FRAC(D_80049A00->h, 0xCCC) - 2;
            if (D_800E1480[arg0][i] == D_800E1200[arg0].x4) {
                gfx_draw_color_box(D_80049A00->x38, &r, D_800D721C, 0);
            } else {
                gfx_draw_color_box(D_80049A00->x38, &r, D_800D7218, 0);
            }
            if (D_800E1480[arg0][i] != -1) {
                if (race_has_rally_rival_times()) {
                    v = race_get_competitor_at_split(D_800E1480[arg0][i], D_800E1200[arg0].x8);
                } else {
                    v = 15;
                }
                sprintf(buf, D_8005B908, D_800E1480[arg0][i] + 1);
                text_draw_string(font, buf, arg1->x + FRAC(D_80049A00->w, 0xF95), y, D_800D7214, 0x12);
                race_get_ranked_driver_name(D_800E1480[arg0][i], D_800E1200[arg0].x8, 0, 1);
                if (text_measure_width(font, D_80054B6C) > D_80049A00->w * 89 / 640) {
                    race_get_ranked_driver_name(D_800E1480[arg0][i], D_800E1200[arg0].x8, 1, 1);
                }
                if (race_has_rally_rival_times()) {
                    text_draw_string(font, D_80054B6C, arg1->x + FRAC(D_80049A00->w, 0x132A), y, D_800D7214, 0x11);
                    t = race_get_split_time_by_place(D_800E1480[arg0][i], D_800E1200[arg0].x8);
                } else {
                    text_draw_string(font, D_8005B910, arg1->x + FRAC(D_80049A00->w, 0x132A), y, D_800D7214, 0x11);
                    t = 3000;
                }
                {
                    s32 px = math_div_fixed(arg1->x << 16, D_80049A00->w << 16) + 0x51E4;
                    s32 py = math_div_fixed(y + 2, D_80049A00->h);
                    k = p[0];

                    hud_draw_time(t, k, k, px, py, D_800D7214, 0x14, 0, 0);
                }
            }
            r.y += r.h;
            y += r.h;
        }
    }
}
