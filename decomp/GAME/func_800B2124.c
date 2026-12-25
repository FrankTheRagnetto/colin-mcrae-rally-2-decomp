/* menu_draw_unlocked_rewards - Draws the page that tells each player what they have just unlocked, such as a new car, with one line for each reward. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad[4]; s16 w, h; u8 pad8[0x30]; u8 vp[4]; } Screen;
extern Screen *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_800D7198[], D_800D71A4[];
extern Rect D_800DED5C;
u8 *car_get_model_name(s32);
s32 text_get_line_height(u8);
void text_set_unused_value(s32);
void text_draw_string(u8, u8 *, s16, s16, u8 *, s32);
u8 race_get_view_count(void);
void text_to_uppercase(u8 *);
void sprintf();
u8 *text_get_string(s32);
void gfx_draw_color_box();
s32 race_get_unlocked_extra(s32);
s32 race_get_won_car(s32);
s32 race_get_reward_flags(s32);
#define W(n) (D_80049A00->w * (n) / 640)
#define H(n) (D_80049A00->h * (n) / 480)

void menu_draw_unlocked_rewards(void) {
    s16 x;
    s32 y;
    s32 i, n;
    u8 *s;

    x = W(0x1E);
    y = H(0xF2);
    n = 0;
    D_800DED5C.x = 0;
    D_800DED5C.y = 0;
    D_800DED5C.w = D_80049A00->w;
    D_800DED5C.h = D_80049A00->h;
    text_set_unused_value(0);
    gfx_draw_color_box(D_80049A00->vp, &D_800DED5C, D_800D71A4, 0);
    gfx_draw_color_box(D_80049A00->vp, &D_800DED5C, D_800D71A4, 0);
    text_draw_string(2, text_get_string(0x49), x, y, D_800D7198, 0x11);
    for (i = 0; i < race_get_view_count(); i++) {
        if (race_get_reward_flags(i) & 0x80) {
            sprintf(D_80054B6C, text_get_string(0x7F), car_get_model_name(race_get_won_car(i)));
            text_to_uppercase(D_80054B6C);
            text_draw_string(0, D_80054B6C, x, y + text_get_line_height(0) + H(5) + (text_get_line_height(0) + H(10)) * i, D_800D7198, 0x11);
            n++;
        } else if (race_get_reward_flags(i) & 0x2000) {
            sprintf(D_80054B6C, text_get_string(0xAD), text_get_string(race_get_unlocked_extra(i) + 0xAD));
            text_to_uppercase(D_80054B6C);
            text_draw_string(0, D_80054B6C, x, y + text_get_line_height(0) + H(5) + (text_get_line_height(0) + H(10)) * i, D_800D7198, 0x11);
            n++;
        }
        if (race_get_reward_flags(i) & 0x1800) {
            sprintf(D_80054B6C, text_get_string(0xBF), text_get_string((race_get_reward_flags(i) & 0x800) ? 5 : 7));
            text_to_uppercase(D_80054B6C);
            text_draw_string(0, D_80054B6C, x, y + text_get_line_height(0) + H(5) + (text_get_line_height(0) + H(10)) * i + (text_get_line_height(0) + H(10)) * n, D_800D7198, 0x11);
            n++;
        }
        if (race_get_reward_flags(i) & 0x300) {
            sprintf(D_80054B6C, text_get_string(0xC1));
            text_to_uppercase(D_80054B6C);
            text_draw_string(0, D_80054B6C, x, y + text_get_line_height(0) + H(5) + (text_get_line_height(0) + H(10)) * i + (text_get_line_height(0) + H(10)) * n, D_800D7198, 0x11);
            n++;
        }
        if (race_get_reward_flags(i) & 0x400) {
            sprintf(D_80054B6C, text_get_string(0xC0));
            text_to_uppercase(D_80054B6C);
            text_draw_string(0, D_80054B6C, x, y + text_get_line_height(0) + H(5) + (text_get_line_height(0) + H(10)) * i + (text_get_line_height(0) + H(10)) * n, D_800D7198, 0x11);
            n++;
        }
    }
}
