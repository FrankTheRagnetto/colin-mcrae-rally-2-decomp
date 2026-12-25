/* hud_draw_clock_panel - Draws the clock panel in the top right corner: the progress bar, a backing box, the running time, and a small picture when the screen is not split side by side. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 unk0; s16 w; s16 h; u8 pad[0x30]; u8 ot[4]; } Screen;
typedef struct { u8 pad0[0x20]; s16 w; s16 h; } Tex;
typedef struct { u8 pad0[0x14]; s32 unk14; u8 pad18[0x30]; } Font;
typedef struct { s16 x, y; } Pos;
extern Screen *D_80049A00;
extern u8 D_800D7200[];
extern u8 D_800D7208[];
extern u8 D_800D7238[];
extern Tex *D_800DED50;
extern Font D_800E1200[];
void hud_draw_progress_bar(void);
u8 race_get_view_count(void);
u8 race_is_taking_turns(void);
u8 race_get_game_mode(void);
u8 race_is_knockout_human_duel(void);
u8 gfx_is_split_stacked(void);
u8 gfx_is_split_side_by_side(void);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
s32 math_div_fixed(s32, s32);
void hud_draw_time(s32, s32, s32, s32, s32, u8 *, s32, s32, s32);
void gfx_draw_picture_part(Tex *, Rect *, Rect *, u8 *, s32, s32);
#define W(k) ((D_80049A00->w * (k)) >> 16)
#define H(k) ((D_80049A00->h * (k)) >> 16)

static inline u8 IsSplit(void) {
    if ((race_get_view_count() < 2 || race_is_taking_turns() || race_get_game_mode() == 4) && !race_is_knockout_human_duel()) {
        return 0;
    }
    return 1;
}

void hud_draw_clock_panel(s32 arg0, Pos *arg1) {
    Rect r;
    Rect src;
    Rect dst;
    s32 dx;
    s32 dy;
    s32 x;
    s32 y;

    hud_draw_progress_bar();
    r.w = W(0x4865) + 1;
    r.x = W(0xAB9B);
    dx = 0;
    dy = 0;
    if (IsSplit()) {
        if (gfx_is_split_stacked()) {
            if (arg0 == 1) {
                dy = D_80049A00->h / 2;
            }
        } else {
            r.w = W(0x2ACC) + 11;
            r.x = W(0xC934) - 10;
            if (arg0 == 0) {
                dx = -D_80049A00->w / 2;
            }
        }
    }
    r.x += dx;
    r.y = dy + H(0x1AAC);
    r.h = H(0x1554);
    gfx_draw_color_box(D_80049A00->ot, &r, D_800D7200, 0);
    if (gfx_is_split_side_by_side()) {
        if (arg0 == 0) {
            r.x += 7;
        } else {
            r.x += 10;
        }
        hud_draw_time(D_800E1200[arg0].unk14, 4, 4, math_div_fixed(r.x << 16, D_80049A00->w << 16), math_div_fixed(arg1->y << 16, D_80049A00->h << 16) + 0x2E66, D_800D7208, 0x21, 0, 0);
    } else {
        hud_draw_time(D_800E1200[arg0].unk14, 4, 4, math_div_fixed((dx + arg1->x) << 16, D_80049A00->w << 16) + 0xAF30, math_div_fixed(arg1->y << 16, D_80049A00->h << 16) + 0x2E66, D_800D7208, 0x21, 0, 0);
    }
    if (!gfx_is_split_side_by_side()) {
{Tex *t = D_800DED50; x = dx + 7; y = dy + 2; dst.x = x - t->w + W(0xF06B); dst.y = y - t->h + H(0x2553) + 4;}
        dst.w = D_800DED50->w;
        dst.h = D_800DED50->h;
        src.x = 0;
        src.y = 0;
        src.w = D_800DED50->w;
        src.h = D_800DED50->h;
        gfx_draw_picture_part(D_800DED50, &src, &dst, D_800D7238, 0, 0);
    }
}
