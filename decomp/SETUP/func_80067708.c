/* menu_draw_service_time_left - Draws the service clock: the time given and the minutes and seconds left, which roll by at most one minute per picture until they match. */
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[4]; s16 w, h; } Scr;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B504[];
extern u8 D_8005B510[];
extern u8 D_80075D94[];
extern u8 D_80075D98[];
extern u8 D_80075D9C[];
extern u8 D_80075DAC[];
extern u8 D_80075DB0[];
extern s32 D_80077B80;
s32 text_measure_width(s32, u8 *);
void sprintf();
u8 *text_get_string(s32);
s32 menu_get_service_player(void);
s32 menu_get_service_time_left(s32);
s32 menu_get_service_time_allowed(s32);
s32 menu_service_get_shown_time(void);
void menu_service_set_shown_time(s32);
u8 menu_service_is_warning_lit(void);
void text_draw_typed(s32, s32, s32, u8 *, s16, s16, u8 *, u8 *, s32);

void menu_draw_service_time_left(void) {
    s32 cur, old, v, x, m;
    u8 *s;

    cur = menu_get_service_time_left(menu_get_service_player());
    old = menu_service_get_shown_time();
    if (cur < old) {
        v = old - 6000;
        if (v < cur) v = cur;
    } else if (cur > old) {
        v = old + 6000;
        if (cur < v) v = cur;
    } else {
        v = cur;
    }
    text_draw_typed(4, 4, 0, text_get_string(0x8C), D_80077B80 * D_80049A00->w / 640, D_80049A00->h * 93 / 480, D_80075D9C, D_80075DAC, 0x11);
    s = text_get_string(0x8D);
    sprintf(D_80054B6C, s, menu_get_service_time_allowed(menu_get_service_player()));
    text_draw_typed(4, 5, 0, D_80054B6C, D_80077B80 * D_80049A00->w / 640, D_80049A00->h * 109 / 480, D_80075D9C, D_80075DAC, 0x11);
    menu_service_set_shown_time(v);
    sprintf(D_80054B6C, D_8005B504, v / 6000, v / 100 - v / 6000 * 60);
    if (menu_service_is_warning_lit()) {
        text_draw_typed(4, 3, 3, D_80054B6C, D_80077B80 * D_80049A00->w / 640, D_80049A00->h * 150 / 480, D_80075D94, D_80075D94, 0x11);
    } else {
        text_draw_typed(4, 3, 3, D_80054B6C, D_80077B80 * D_80049A00->w / 640, D_80049A00->h * 150 / 480, D_80075D98, D_80075DB0, 0x11);
    }
    x = D_80077B80 * D_80049A00->w / 640 + text_measure_width(3, D_80054B6C);
    sprintf(D_80054B6C, D_8005B510);
    if (menu_service_is_warning_lit()) {
        text_draw_typed(4, 0, 0, D_80054B6C, x, D_80049A00->h * 144 / 480, D_80075D94, D_80075D94, 0x11);
    } else {
        text_draw_typed(4, 0, 0, D_80054B6C, x, D_80049A00->h * 144 / 480, D_80075D98, D_80075DB0, 0x11);
    }
}
