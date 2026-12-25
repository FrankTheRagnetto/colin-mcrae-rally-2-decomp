/* hud_draw_codriver_arrows - Draws the co-driver's arrow at the top of the screen, turning it in and out like a card, plus the start lights and the wrong-way message. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, a; } Color;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s16 v[11]; } Curve;
typedef struct { u8 pad[0x20]; s16 w, h; } Sprite;
typedef struct { s16 x, y, w, h; } Screen;
typedef struct { s32 first, second; u32 time : 8; u32 shown : 1; u32 done : 1; u32 rest : 22; } Message;
extern s16 D_80013140[];
extern Screen *D_80049A00;
extern u8 D_80054B6C[];
extern Color D_8005B4F4;
extern Curve D_8005B4F8;
extern u8 D_800D6ED0[];
extern u8 D_800DB20C[];
extern s32 D_800DB210;
extern Message D_800DB228[][5];
s32 gfx_is_split_stacked(void);
void * save_get_player_race_display(u8);
s32 race_has_rival_cars(void);
u8 * text_get_string(s32);
u8 race_is_paused(void);
s32 menu_is_race_display_open(s32);
u8 race_get_current_turn(void);
s32 cam_get_view_kind(u8);
s32 gfx_is_split_screen(void);
s32 math_mul_fixed(s32, s32);
void sprintf();
void gfx_draw_picture_part(Sprite *, Rect *, Rect *, Color *, s32, s32);
void hud_draw_message(u8 *, u8 *, s32, s32, s32, s32);
void snd_queue_pace_note_words(s32);
u8 hud_pick_pace_note_picture(s32, Sprite **, Rect *, u8 *, Color *);
void hud_draw_countdown_board(s32, s32);

static inline u8 visible(void)
{
    if (race_is_arcade() & 0xFF) return 0;
    return 1;
}

#define SETUP(w) (*(u8 *)save_get_player_race_display(race_get_current_turn() + (w)) & 3)
#define SCALE(w, a) ((u32)math_mul_fixed(((w) / 2) << 16, D_80013140[((a) + 0x400) & 0xFFF] << 2) >> 15)

void hud_draw_codriver_arrows(s32 who)
{
    s32 top;
    u8 any = 0;
    s32 left = 0;
    Color c1 = D_8005B4F4;
    Color c2 = D_8005B4F4;
    Rect r1, r2;
    Rect d1, d2;
    Sprite *spr1;
    Sprite *spr2 = 0;
    u8 f1 = 0;
    u8 f2 = 0;
    Curve curve = D_8005B4F8;
    s32 down = 0;
    u8 split;
    s32 i;
    u8 ok, two;
    s16 a, b;
    s32 t;

    if ((race_has_rival_cars() & 0xFF) && D_800DB210 != -1) {
        if (gfx_is_split_screen() & 0xFF) {
            if (who == 1) hud_draw_countdown_board(1, D_800DB210);
        } else {
            hud_draw_countdown_board(who, D_800DB210);
        }
    }
    split = 0;
    if (gfx_is_split_screen() & 0xFF) {
        split = 1;
        if (gfx_is_split_stacked() & 0xFF) {
            if (who == 1) down = D_80049A00->h / 2;
            if (cam_get_view_kind(who) == 2) {
                s32 k = D_80049A00->h / 8 + 4;
                down += k;
                left = 0x2E - ((D_80049A00->w * 0x7400) >> 16);
            }
        } else if (who == 0) {
            left = -D_80049A00->w / 4;
            down = (D_80049A00->h * 0x2333) >> 16;
        } else {
            left = D_80049A00->w / 4;
            down = (D_80049A00->h * 0x2333) >> 16;
        }
    }
    t = 0;
    if (!split) t = (SETUP(who) == 1) * 16;
    top = ((D_80049A00->h * 0x1000) >> 16) + t;
    if (D_800DB20C[who] != 0 || (menu_is_race_display_open(who) & 0xFF)) {
        sprintf(D_80054B6C, text_get_string(0x57));
        hud_draw_message(D_80054B6C, D_800D6ED0, who, 1, -1, -1);
    }
    if (visible()) {
        for (i = 0; i < 5; i++) {
            if (D_800DB228[who][i].shown) {
                ok = hud_pick_pace_note_picture(D_800DB228[who][i].first, &spr1, &r1, &f1, &c1);
            } else if ((menu_is_race_display_open(who) & 0xFF) && race_is_paused()) {
                if (!D_800DB228[who][i].shown) ok = hud_pick_pace_note_picture(0x14, &spr1, &r1, &f1, &c1);
                else ok = hud_pick_pace_note_picture(D_800DB228[who][i].first, &spr1, &r1, &f1, &c1);
            } else {
                continue;
            }
            {
                two = 0;
                if (D_800DB228[who][i].second != 0 && hud_pick_pace_note_picture(D_800DB228[who][i].second, &spr2, &r2, &f2, &c2)) {
                    any = 1;
                    two = 1;
                }
                if (!D_800DB228[who][i].done) {
                    if (!(gfx_is_split_screen() & 0xFF)) {
                        snd_queue_pace_note_words(D_800DB228[who][i].first);
                        if (D_800DB228[who][i].second != 0) snd_queue_pace_note_words(D_800DB228[who][i].second);
                    }
                    D_800DB228[who][i].done = 1;
                }
                if (!ok && !any) break;
                d1.w = spr1->w;
                d1.h = spr1->h;
                if (two) {
                    d2.w = spr2->w;
                    d2.h = spr2->h;
                }
                d1.y = top;
                d2.y = top;
                if (i == 0 && SETUP(who) != 2) {
                    if (two) {
                        s32 k = 50 - D_800DB228[who][0].time;
                        if (k < 10) a = -curve.v[10 - k];
                        else if (k < 20) a = 0;
                        else if (k < 30) a = -curve.v[k - 20];
                        else a = 0x400;
                        if (k < 20) {
full:
 b = 0x400;
 }
                        else if (k < 30) b = -curve.v[30 - k];
                        else if (k < 40) b = 0;
                        else if (k < 50) b = -curve.v[k - 40];
                        else goto full;
                    } else {
                        s32 k = 50 - D_800DB228[who][0].time;
                        if (k >= 40) a = -curve.v[k - 40];
                        else if (k > 10) a = 0;
                        else a = curve.v[10 - k];
                    }
                    if (!D_800DB228[who][i].shown) a = 0;
                    d2.y += down;
                    d1.y += down;
                    if (a != 0) d1.w = SCALE(d1.w, a);
                    if (!ok) d1.w = 0;
                    if (two) d2.w = SCALE(d2.w, b);
                    else d2.w = 0;
                    if (!two) {
                        d1.x = left + ((D_80049A00->w * 0x8000) >> 16) - d1.w / 2;
                        if (ok) {
                            if (f1) gfx_draw_picture_part(spr1, &r1, &d1, &c1, 1, 0);
                            else gfx_draw_picture_part(spr1, &r1, &d1, &c1, 0, 0);
                        }
                    } else {
                        d1.x = left + ((D_80049A00->w * 0x8000) >> 16) - (d1.w + d2.w) / 2;
                        if (ok) {
                            if (f1) {
                                if (d1.w != 0) gfx_draw_picture_part(spr1, &r1, &d1, &c1, 1, 0);
                            } else {
                                gfx_draw_picture_part(spr1, &r1, &d1, &c1, 0, 0);
                            }
                        }
                        d2.x = d1.x + d1.w;
                        if (any && d2.w != 0) {
                            if (f2) gfx_draw_picture_part(spr2, &r2, &d2, &c2, 1, 0);
                            else gfx_draw_picture_part(spr2, &r2, &d2, &c2, 0, 0);
                        }
                    }
                }
            }
        }
    }
}
