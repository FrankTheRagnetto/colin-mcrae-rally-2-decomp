/* hud_draw_arcade_panel - Draws the arcade race panel at the top of the screen: running time, lap number (or laps led out of those needed) and position. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad0[4]; s16 w, h; u8 pad8[0x30]; u8 list[4]; } Scr;
typedef struct { u8 pad0[0x14]; s32 unk14; u8 pad18[0x30]; } Car;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B8F0[];
extern u8 D_8005B8F4[];
extern u8 D_8005B8F8[];
extern u8 D_800D7200[];
extern u8 D_800D7208[];
extern Car D_800E1200[];
s32 math_div_fixed(s32, s32);
s32 text_measure_width(s32, u8 *);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
u8 race_get_game_mode(void);
u8 race_is_taking_turns(void);
u8 gfx_is_split_stacked(void);
u8 race_get_lap_count(void);
u8 race_is_knockout_human_duel(void);
u8 race_get_view_count(void);
u8 race_is_head_to_head_stage(void);
u8 race_is_duel_rule_on(void);
s32 race_get_duel_rule(void);
s32 race_get_laps_to_lead(void);
void sprintf();
u8 *text_get_string(s32);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
void hud_draw_time(s32, u8, u8, s32, s32, u8 *, s32, s32, s32);
s32 race_get_lap(s32);
s32 race_get_car_position(s32);
s32 race_get_laps_led(s32);

static inline u8 split(void) {
    if (race_get_view_count() < 2 || race_is_taking_turns() || race_get_game_mode() == 4) {
        if (!race_is_knockout_human_duel()) return 0;
    }
    return 1;
}

void hud_draw_arcade_panel(s32 arg0) {
    Rect r;
    s32 a, b, c;
    s32 ox, oy;
    u8 f1, f2;
    s32 n, tot;
    s32 x;

    a = D_80049A00->w * 3 / 640;
    b = D_80049A00->w * 0x2C / 640;
    c = D_80049A00->h * 3 / 480;
    f1 = 0;
    f2 = 0;
    ox = 0;
    oy = 0;
    if (split()) {
        if (gfx_is_split_stacked()) {
            if (arg0 == 1) oy = D_80049A00->h / 2;
        } else {
            if (arg0 == 0) ox = -D_80049A00->w / 2;
        }
    }
    r.w = (D_80049A00->w * 0x4865 >> 16) + 1;
    r.x = ox + (D_80049A00->w * 0xAB9B >> 16);
    r.y = oy + (D_80049A00->h * 0x1000 >> 16);
    r.h = D_80049A00->h * 0x2000 >> 16;
    r.h = D_80049A00->h * 0x35 / 480;
    gfx_draw_color_box(D_80049A00->list, &r, D_800D7200, 0);
    hud_draw_time(D_800E1200[arg0].unk14, 4, 4, math_div_fixed((r.x + a + 0x10) << 16, D_80049A00->w << 16),
                  math_div_fixed((r.y + r.h - c + 1) << 16, D_80049A00->h << 16), D_800D7208, 0x21, 0, 0);
    n = race_get_lap(arg0);
    tot = race_get_lap_count();
    if (race_is_duel_rule_on()) {
        switch (race_get_duel_rule()) {
        case 1: f1 = 1; break;
        case 2: f2 = 1; break;
        }
    }
    if (f2) {
        sprintf(D_80054B6C, D_8005B8F0, text_get_string(0xBC));
        x = r.x + a;
        text_draw_string(0, D_80054B6C, x, r.y + c - D_80049A00->h / 240, D_800D7208, 9);
        x += text_measure_width(0, D_80054B6C);
        sprintf(D_80054B6C, D_8005B8F4, race_get_laps_led(arg0));
        text_draw_string(7, D_80054B6C, x, r.y + c, D_800D7208, 9);
        x += text_measure_width(7, D_80054B6C);
        sprintf(D_80054B6C, D_8005B8F8);
        text_draw_string(0, D_80054B6C, x, r.y + c - D_80049A00->h / 240, D_800D7208, 9);
        x += text_measure_width(0, D_80054B6C);
        sprintf(D_80054B6C, D_8005B8F4, race_get_laps_to_lead());
        text_draw_string(7, D_80054B6C, x, r.y + c, D_800D7208, 9);
    } else if (race_get_game_mode() == 7 || f1) {
        if (n < 0) n = 0;
        n++;
        sprintf(D_80054B6C, D_8005B8F0, text_get_string(0x2F));
        x = r.x + a;
        text_draw_string(0, D_80054B6C, x, r.y + c - D_80049A00->h / 240, D_800D7208, 9);
        x += text_measure_width(0, D_80054B6C);
        sprintf(D_80054B6C, D_8005B8F4, n % 100);
        text_draw_string(7, D_80054B6C, x, r.y + c, D_800D7208, 9);
    } else if (!race_is_head_to_head_stage()) {
        if (n < 0) n = 0;
        if (n < tot) n++;
        sprintf(D_80054B6C, D_8005B8F0, text_get_string(0x2F), n, tot);
        x = r.x + a;
        text_draw_string(0, D_80054B6C, x, r.y + c - D_80049A00->h / 240, D_800D7208, 9);
        x += text_measure_width(0, D_80054B6C);
        sprintf(D_80054B6C, D_8005B8F4, n % 100);
        text_draw_string(7, D_80054B6C, x, r.y + c, D_800D7208, 9);
        x += text_measure_width(7, D_80054B6C);
        sprintf(D_80054B6C, D_8005B8F8);
        text_draw_string(0, D_80054B6C, x, r.y + c - D_80049A00->h / 240, D_800D7208, 9);
        x += text_measure_width(0, D_80054B6C);
        sprintf(D_80054B6C, D_8005B8F4, tot);
        text_draw_string(7, D_80054B6C, x, r.y + c, D_800D7208, 9);
    }
    sprintf(D_80054B6C, text_get_string(0x99));
    text_draw_string(0, D_80054B6C, r.x + r.w - b, r.y + c - D_80049A00->h / 240, D_800D7208, 0xC);
    sprintf(D_80054B6C, D_8005B8F4, race_get_car_position(arg0) + 1);
    text_draw_string(8, D_80054B6C, r.x + r.w - a, r.y + c, D_800D7208, 0xC);
}
