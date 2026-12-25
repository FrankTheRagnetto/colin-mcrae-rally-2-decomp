/* menu_draw_time_trial_ranking - Draws the final page of a time trial where players take turns: everyone who drove, fastest first, with position, name, car and time. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 p; s16 w, h; u8 q[0x30]; s32 f38; } G;
extern G *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B83C[];
extern u8 D_8005B85C[];
extern u8 D_8005B864[];
extern Col D_800D7198;
extern Col D_800D71A4;
extern s32 D_800D71AC[];
extern u8 D_800D71BC[];
extern Rect D_800DED5C;
s32 car_get_model_name(s32);
void text_set_unused_value(s32);
s32 race_get_player_driver_name(s32);
s32 race_get_player_car(s32);
void text_draw_string(s32, u8 *, s16, s16, Col *, s32);
s32 track_get_rally(void);
s32 track_get_stage(void);
u8 *text_format(u8 *, u8 *, s32);
void text_to_uppercase(u8 *);
void text_to_lowercase(u8 *);
void sprintf();
u8 *text_get_string(s32);
void gfx_draw_color_box(s32 *, Rect *, Col *, s32);
s32 race_get_current_turn(void);
void menu_draw_position_box_outline(s32, s32);
void menu_draw_page_heading(s32, s32, u8 *, u8 *, u8 *, s32);

#define W(n) (D_80049A00->w * (n) / 640)
#define H(n) (D_80049A00->h * (n) / 480)

void menu_draw_time_trial_ranking(void) {
    s32 i, y;

    D_800DED5C.x = 0;
    D_800DED5C.y = 0;
    D_800DED5C.w = D_80049A00->w;
    D_800DED5C.h = D_80049A00->h;
    text_set_unused_value(0);
    gfx_draw_color_box(&D_80049A00->f38, &D_800DED5C, &D_800D71A4, 0);
    gfx_draw_color_box(&D_80049A00->f38, &D_800DED5C, &D_800D71A4, 0);
    if ((u8)track_get_stage() == 10) {
        menu_draw_page_heading(W(30), H(67), text_get_string((u8)track_get_rally()), text_get_string(0xBA), text_get_string(0x9A), 0);
    } else {
        menu_draw_page_heading(W(30), H(67), text_get_string((u8)track_get_rally()), text_format(D_8005B85C, text_get_string(0x40), (u8)track_get_stage() + 1), text_get_string(0x9A), 0);
    }
    switch ((u8)race_get_current_turn()) {
    case 1:
        y = H(80);
        break;
    case 2:
        y = H(50);
        break;
    case 3:
        y = H(20);
        break;
    }
    for (i = 0; i < (u8)race_get_current_turn() + 1; i++) {
        sprintf(D_80054B6C, race_get_player_driver_name(D_800D71BC[i]));
        text_to_lowercase(D_80054B6C);
        text_draw_string(1, D_80054B6C, W(92), y + H(128) - D_80049A00->h / 60 + H(52) * i, &D_800D7198, 9);
        sprintf(D_80054B6C, car_get_model_name((u8)race_get_player_car(D_800D71BC[i])));
        text_to_uppercase(D_80054B6C);
        text_draw_string(0, D_80054B6C, W(92), y + H(165) + H(52) * i, &D_800D7198, 0x11);
        sprintf(D_80054B6C, D_8005B83C, D_800D71AC[i] / 6000, D_800D71AC[i] / 100 - D_800D71AC[i] / 6000 * 60, D_800D71AC[i] % 100);
        text_draw_string(1, D_80054B6C, W(542), y + D_80049A00->h / 80 + H(128) - D_80049A00->h / 60 + H(52) * i, &D_800D7198, 9);
        menu_draw_position_box_outline(i, y);
        sprintf(D_80054B6C, D_8005B864, i + 1);
        text_draw_string(1, D_80054B6C, W(32) + (W(66) - W(32)) / 2, y + H(128) + H(52) * i + (H(165) - H(128)) / 2 + H(8), &D_800D7198, 0x12);
    }
}
