/* menu_draw_knockout_match_result - Draws the page that says how a knockout match of the challenge ended: who won if a person did, or the message for a player beaten by the computer. (a best reading, not sure) */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad0[4]; s16 w, h; u8 pad8[0x30]; u8 list[4]; } Scr;
typedef struct { u8 a : 5; u32 b : 5; u32 c : 22; u32 unk4; u32 unk8; } Duel;
typedef struct { u32 a : 3; u32 b : 3; u32 c : 26; } Mode;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B8C0[];
extern Duel *D_800D7194;
extern u8 D_800D7198[];
extern u8 D_800D71A4[];
extern Rect D_800DED5C;
s32 text_get_line_height(s32);
void text_set_unused_value(s32);
u8 *race_get_player_driver_name(s32);
Mode *race_get_knockout_bracket(void);
void text_to_uppercase(u8 *);
u8 *text_get_string(s32);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
s32 race_get_current_turn(void);
u8 race_is_knockout_winner_human(Duel *);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
void sprintf();

void menu_draw_knockout_match_result(void) {
    u8 buf[8];
    s32 x, y;
    Mode *m;

    x = D_80049A00->w * 30 / 640;
    y = D_80049A00->h * 242 / 480;
    m = race_get_knockout_bracket();
    D_800DED5C.x = 0;
    D_800DED5C.y = 0;
    D_800DED5C.w = D_80049A00->w;
    D_800DED5C.h = D_80049A00->h;
    text_set_unused_value(0);
    gfx_draw_color_box(D_80049A00->list, &D_800DED5C, D_800D71A4, 0);
    gfx_draw_color_box(D_80049A00->list, &D_800DED5C, D_800D71A4, 0);
    if (race_is_knockout_winner_human(D_800D7194)) {
        text_draw_string(2, text_get_string(0x49), x, y, D_800D7198, 0x11);
        if (D_800D7194->unk4 <= D_800D7194->unk8) {
            sprintf(buf, race_get_player_driver_name((race_get_current_turn() + D_800D7194->a) & 0xFF));
        } else {
            sprintf(buf, race_get_player_driver_name((race_get_current_turn() + D_800D7194->b) & 0xFF));
        }
        sprintf(D_80054B6C, text_get_string(m->b >= 4 ? 0x7D : 0x7E), buf);
    } else {
        sprintf(buf, race_get_player_driver_name((race_get_current_turn() + D_800D7194->a) & 0xFF));
        sprintf(D_80054B6C, D_8005B8C0, text_get_string(0x88), buf);
        text_draw_string(2, D_80054B6C, x, y, D_800D7198, 0x11);
        if (m->b < 4 && m->a != 1) {
            sprintf(D_80054B6C, text_get_string(0x91));
        } else {
            sprintf(D_80054B6C, text_get_string(0x92));
        }
    }
    text_to_uppercase(D_80054B6C);
    text_draw_string(0, D_80054B6C, x, y + text_get_line_height(0) + D_80049A00->h / 96, D_800D7198, 0x11);
}
