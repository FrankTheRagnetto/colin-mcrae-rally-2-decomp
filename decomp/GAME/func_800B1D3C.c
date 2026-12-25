/* menu_draw_championship_final_places - Draws the end-of-championship page: the difficulty and where each player finished overall, first, second, third and so on. While moving on from it, it only darkens the screen. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 p0; s16 w, h; u8 pad[0x30]; u8 env[4]; } Scr;
extern Scr *D_80049A00;
extern s8 D_80054B6C[];
extern s8 D_8005B878[];
extern u8 *D_800D718C;
extern u8 D_800D7198[];
extern u8 D_800D71A4[];
extern Rect D_800DED5C;
extern u8 D_800DFF84[];
void text_draw_string(s32, s8 *, s16, s16, u8 *, s32);
s32 text_get_line_height(s32);
void text_set_unused_value(s32);
u8 race_get_player_count(void);
u8 race_get_difficulty(void);
s8 *race_get_player_driver_name(u8);
u8 race_is_championship_finale(void);
s32 race_get_championship_place(s32);
void text_to_uppercase(s8 *);
void sprintf();
s8 *text_get_string(s32);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
void menu_draw_page_heading(s32, s32, s8 *, ...);
s32 race_get_player_competitor_number(s32);

static inline void clear(void) {
    D_800DED5C.x = 0;
    D_800DED5C.y = 0;
    D_800DED5C.w = D_80049A00->w;
    D_800DED5C.h = D_80049A00->h;
    text_set_unused_value(0);
    gfx_draw_color_box(D_80049A00->env, &D_800DED5C, D_800D71A4, 0);
    gfx_draw_color_box(D_80049A00->env, &D_800DED5C, D_800D71A4, 0);
}

void menu_draw_championship_final_places(void) {
    s8 buf[100];
    s32 i, k; s32 x, y; x = D_80049A00->w * 30 / 640, y = D_80049A00->h * 242 / 480;

    if (D_800D718C == D_800DFF84) {
        clear();
        menu_draw_page_heading(D_80049A00->w * 30 / 640, D_80049A00->h * 242 / 480, text_get_string(0x42), text_get_string(race_get_difficulty() + 0x8E), 0);
        for (i = 0; i < race_get_player_count();) {
            k = race_get_championship_place(race_get_player_competitor_number(i));
            switch (k) {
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
                sprintf(buf, text_get_string(0x54), k + 1);
                sprintf(D_80054B6C, D_8005B878, race_get_player_driver_name(i), buf);
                break;
            }
            text_to_uppercase(D_80054B6C);
            text_draw_string(0, D_80054B6C, D_80049A00->w * 30 / 640, D_80049A00->h * 242 / 480 + (text_get_line_height(0) + D_80049A00->h * 10 / 480) * (i++ + 1), D_800D7198, 0x11);
        }
    } else if (!race_is_championship_finale()) {
        clear();
    }
}
