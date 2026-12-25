/* menu_draw_loading_bar - Draws the loading bar at the bottom right of the loading screen: a row of 11 little squares that change colour as loading goes on. */
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 p0; s16 w, h; u8 pad[0x30]; u8 env[4]; } Scr;
typedef struct { u32 lo : 3; u32 hi : 3; u32 rest : 26; } Tab;
extern Scr *D_80049A00;
extern u8 D_800D6BA8[];
extern u8 D_800D6BB0[];
extern Rect D_800DA278;
u8 race_get_game_mode(void);
u8 race_is_taking_turns(void);
Tab *race_get_knockout_bracket(void);
void gfx_present_frame(void);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
u8 race_get_current_turn(void);

#define S (D_80049A00->w * 8 / 640)
#define G (D_80049A00->w * 3 / 640)
static inline u8 hidden(void) {
    Tab *t = race_get_knockout_bracket();
    if (race_get_game_mode() == 4 && t->hi > 5 - t->lo) return 1;
    if (race_is_taking_turns() && race_get_current_turn()) return 1;
    return 0;
}

static inline s32 on(s32 p, s32 l) { return p < 100 && p <= l; }
void menu_draw_loading_bar(s32 pct, u8 flip) {
    s32 i, lim;

    if (!hidden()) {
        for (i = 0; i < 11; i++) {
            D_800DA278.x = D_80049A00->w * 616 / 640 - S * 11 - G * 10 + i * S + i * G;
            D_800DA278.y = D_80049A00->h * 434 / 480 - 6;
            D_800DA278.w = S;
            D_800DA278.h = S;
            lim = (i + 1) * 100 / 11;
            if (pct < 100 && pct <= lim) {
                gfx_draw_color_box(D_80049A00->env, &D_800DA278, D_800D6BA8, 0);
            } else {
                gfx_draw_color_box(D_80049A00->env, &D_800DA278, D_800D6BB0, 0);
            }
        }
        if (flip) gfx_present_frame();
    }
}
