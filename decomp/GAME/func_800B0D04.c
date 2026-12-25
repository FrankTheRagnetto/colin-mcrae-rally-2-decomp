/* menu_draw_rally_final_places - Draws the end-of-rally page that says where each player finished, first, second, third and so on, with an extra message if nobody made the top six. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 unk0; s16 w, h; u8 pad8[0x30]; u8 unk38[1]; } Scr;
typedef struct { s16 x, y, w, h; } Rect;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B878[];
extern u8 D_800D7198[];
extern u8 D_800D71A4[];
extern Rect D_800DED5C;
void text_draw_string(s32, u8 *, s16, s16, void *, s32);
s32 text_get_line_height(s32);
void text_set_unused_value(s32);
u8 race_get_player_count(void);
u8 *race_get_player_driver_name(u8);
u8 track_get_rally(void);
s32 race_get_rally_place(s32);
void text_to_uppercase(u8 *);
void sprintf();
u8 *text_get_string(s32);
void gfx_draw_color_box(void *, Rect *, void *, s32);
void menu_draw_page_heading(s32, s32, u8 *, u8 *, u8 *, s32);
s32 race_get_player_competitor_number(s32);

void menu_draw_rally_final_places(void) {
    u8 buf[100];
    s32 i, min, x, y, n;

    x = D_80049A00->w * 30 / 640;
    y = D_80049A00->h * 242 / 480;
    D_800DED5C.x = 0;
    D_800DED5C.y = 0;
    D_800DED5C.w = D_80049A00->w;
    D_800DED5C.h = D_80049A00->h;
    text_set_unused_value(0);
    gfx_draw_color_box(D_80049A00->unk38, &D_800DED5C, D_800D71A4, 0);
    gfx_draw_color_box(D_80049A00->unk38, &D_800DED5C, D_800D71A4, 0);
    min = 99;
    for (i = 0; i < race_get_player_count(); i++) {
        if (race_get_rally_place(15 - i) < min) {
            min = race_get_rally_place(15 - i);
        }
    }
    if (min < 6) {
        menu_draw_page_heading(x, y, text_get_string(track_get_rally()), text_get_string(0x41), text_get_string(0x49), 0);
    } else {
        menu_draw_page_heading(x, y, text_get_string(track_get_rally()), text_get_string(0x41), text_get_string(0x88), 0);
    }
    for (i = 0; i < race_get_player_count(); i++) {
        n = race_get_rally_place(race_get_player_competitor_number(i));
        switch (n) {
        case 0:
            sprintf(D_80054B6C, D_8005B878, race_get_player_driver_name(i), text_get_string(0x51));
            break;
        case 1:
            sprintf(D_80054B6C, D_8005B878, race_get_player_driver_name(i), text_get_string(0x52));
            break;
        case 2:
            sprintf(D_80054B6C, D_8005B878, race_get_player_driver_name(i), text_get_string(0x53));
            break;
        default:
            sprintf(buf, text_get_string(0x54), n + 1);
            sprintf(D_80054B6C, D_8005B878, race_get_player_driver_name(i), buf);
            break;
        }
        text_to_uppercase(D_80054B6C);
        text_draw_string(0, D_80054B6C, D_80049A00->w * 30 / 640, y + text_get_line_height(0) + D_80049A00->h * 10 / 480 + D_80049A00->h * 20 / 480 * i, D_800D7198, 0x11);
    }
    if (min >= 6) {
        if (track_get_rally() == 7) {
            sprintf(D_80054B6C, text_get_string(0xD7));
        } else {
            sprintf(D_80054B6C, text_get_string(0xBB));
        }
        text_to_uppercase(D_80054B6C);
        text_draw_string(0, D_80054B6C, x, y + text_get_line_height(0) + D_80049A00->h * 10 / 480 + D_80049A00->h * 20 / 480 * i, D_800D7198, 0x11);
    }
    text_set_unused_value(0);
}
