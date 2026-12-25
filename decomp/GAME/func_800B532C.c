/* hud_draw_split_gap - Draws how much faster or slower the player was at the last checkpoint, in one colour with one sign when ahead and another when behind. On the pause page for the race screen it shows a made-up example. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 p; s16 w, h; } G;
typedef struct { s32 f0, f4, f8, fC, f10; u8 p[0x34]; } Rec;
extern G *D_80049A00;
extern s32 D_800D71D8;
extern Col D_800D71E0;
extern Col D_800D71E4;
extern Col D_800D7224[];
extern Rec D_800E1200[];
extern s32 D_800E1464[];
extern s32 D_800E1474;
extern u8 D_800E14A8[];
extern u8 D_800E14C4[];
s32 math_div_fixed(s32, s32);
s32 race_get_game_mode(void);
s32 gfx_is_split_stacked(void);
s32 race_is_head_to_head_stage(void);
s32 race_is_paused(void);
s32 menu_is_race_display_open(s32);
void hud_draw_time_gap(s32, s32, u8, u8, s32, s32, Col *, s32, u8, u8);

static __inline__ u8 Show(void) {
    if (((u8)race_get_view_count() < 2 || (u8)race_is_taking_turns() || (u8)race_get_game_mode() == 4) && !(u8)race_is_knockout_human_duel()) {
        return 0;
    }
    return 1;
}

void hud_draw_split_gap(s32 arg0) {
    Rect r;
    Col col;
    s32 n, a, b, x, y;

    if ((u8)race_get_game_mode() == 6 || (u8)race_get_game_mode() == 5 || (u8)race_is_head_to_head_stage()) {
        col = D_800D7224[arg0];
        n = D_800E1200[arg0].f8;
        a = D_800E1464[arg0];
        b = 0;
    } else {
        D_800E14C4[arg0] = 0;
        a = D_800E1200[arg0].fC;
        col = D_800D7224[arg0];
        n = D_800E1200[arg0].f8;
        b = D_800E1200[arg0].f10;
        if ((u8)race_get_game_mode() == 3 || (u8)race_get_game_mode() == 7) {
            if (!((u8)menu_is_race_display_open(arg0) && (u8)race_is_paused())) {
                if (D_800E1474 == D_800D71D8 || D_800E1474 == 0) return;
            }
        }
    }
    if (D_800E14A8[arg0]) {
        col.a = 0xFF;
    } else {
        col.a = 0;
    }
    if (Show() && !(u8)gfx_is_split_stacked()) {
        r.w = (D_80049A00->w * 0x2ACC >> 16) + 1;
        r.x = D_80049A00->w * 0xC934 >> 16;
    } else {
        r.w = (D_80049A00->w * 0x4865 >> 16) + 1;
        r.x = D_80049A00->w * 0xAB9B >> 16;
    }
    race_get_game_mode();
    if ((u8)menu_is_race_display_open(arg0) && (u8)race_is_paused()) {
        if (a == -1 || col.a == 0 || n == 0) {
            col.a = 0xFF;
            if (n <= 0) {
                a = 0x1C3E;
                n = 1;
                b = 0x1BBC;
            }
        }
    }
    if (a == -1 || col.a == 0 || n == 0) return;
    x = 0;
    y = 0;
    if (Show()) {
        if (arg0 == 0 && (u8)gfx_is_split_stacked()) {
            y = -D_80049A00->h / 2;
        }
        if (arg0 == 1 && !(u8)gfx_is_split_stacked()) {
            x = D_80049A00->w / 2;
        }
    }
    if (Show() && (u8)gfx_is_split_stacked() && arg0 == 0) {
        y += 6;
    } else {
        y -= 6;
    }
    r.x = x + (D_80049A00->w * 0xC00 >> 16);
    r.w = (D_80049A00->w * 0x1999 >> 16) + 1;
    r.y = y + (D_80049A00->h * 0xD668 >> 16);
    r.h = D_80049A00->h * 0xCCC >> 16;
    r.y = r.y + r.h - 1;
    if (D_800E14C4[arg0] == 0) {
        if (b >= a) {
            a = b - a;
            hud_draw_time_gap(a, 0, 6, 6, math_div_fixed((r.x << 16) + 0x40000, D_80049A00->w << 16), math_div_fixed((r.y + 1) << 16, D_80049A00->h << 16), &D_800D71E0, 9, 1, 1);
        } else {
            a = a - b;
            hud_draw_time_gap(a, 0, 5, 5, math_div_fixed((r.x << 16) + 0x40000, D_80049A00->w << 16), math_div_fixed((r.y + 1) << 16, D_80049A00->h << 16), &D_800D71E4, 9, 0, 1);
        }
    } else {
        hud_draw_time_gap(-1, 0, 6, 6, math_div_fixed((r.x << 16) + 0x40000, D_80049A00->w << 16), math_div_fixed((r.y + 1) << 16, D_80049A00->h << 16), &D_800D71E0, 9, 1, 1);
    }
}
