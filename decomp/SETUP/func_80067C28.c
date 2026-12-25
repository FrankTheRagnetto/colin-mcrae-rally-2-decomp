/* menu_draw_service_car_info - Writes four lines of text about the current player's car on the set-up page; the first line is in a different lettering. (a best reading, not sure) */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 p0; s16 w, h; } Scr;
extern Scr *D_80049A00;
extern u8 D_80075D9C[];
extern u8 D_80075DAC[];
extern s32 D_80077B80;
s32 car_get_base_model(u8);
u8 race_get_player_car(u8);
u8 *text_get_string(s32);
u8 menu_get_service_player(void);
void text_draw_typed(s32, s32, s32, u8 *, s16, s16, u8 *, u8 *, s32);

static inline void line(s32 a, s32 k, s32 y) {
    text_draw_typed(3, a, 0, text_get_string(car_get_base_model(race_get_player_car(menu_get_service_player())) * 4 + k), D_80077B80 * D_80049A00->w / 640, y * D_80049A00->h / 480, D_80075D9C, D_80075DAC, 0x11);
}

void menu_draw_service_car_info(void) {
    line(4, 0x4C, 180);
    line(5, 0x4D, 194);
    line(5, 0x4E, 208);
    line(5, 0x4F, 222);
}
