/* menu_draw_choice_list - Draws an after-race page of choices, such as continue, restart or quit: each line has a title and a smaller explanation, and the chosen line is highlighted. One line can name the player who drives next. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 unk0; s16 w, h; u8 pad8[0x30]; u8 list[4]; } Scr;
typedef struct { u8 pad[0x1C]; s32 f1C; s16 w, h; } Spr;
typedef struct { s16 id; s16 p2; s16 act; u8 p6[14]; } Item;
typedef struct { u8 *text; s16 id; s8 n; s8 cur; s32 p8[3]; Item it[1]; } Menu;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B878[];
extern u8 D_800D7198[];
extern u8 D_800D719C[];
extern u8 D_800D71A4[];
extern Rect D_800DED5C;
void sys_fill_memory(void *, s32, s32);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
void text_set_unused_value(s32);
u8 *race_get_player_driver_name(u8);
void sprintf();
u8 *text_get_string(s32);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
void gfx_draw_picture_part(Spr *, s32 *, Rect *, u8 *, s32, s32);
Spr *menu_get_selected_line_picture(void);
Spr *menu_get_plain_line_picture(void);
s32 race_get_current_turn(void);
#define X(n) (D_80049A00->w * (n) / 640)
#define Y(n) (D_80049A00->h * (n) / 480)

static inline void clear(void) {
    D_800DED5C.x = 0;
    D_800DED5C.y = 0;
    D_800DED5C.w = D_80049A00->w;
    D_800DED5C.h = D_80049A00->h;
    text_set_unused_value(0);
    gfx_draw_color_box(D_80049A00->list, &D_800DED5C, D_800D71A4, 0);
    gfx_draw_color_box(D_80049A00->list, &D_800DED5C, D_800D71A4, 0);
}

void menu_draw_choice_list(Menu *arg0) {
    Rect r;
    s32 z[3];
    s32 i, x;

    sys_fill_memory(z, 0, 12);
    x = X(30);
    clear();
    text_draw_string(2, text_get_string(0x56), x, Y(67), D_800D7198, 0x11);
    r.x = X(109);
    r.w = menu_get_selected_line_picture()->w;
    r.h = menu_get_selected_line_picture()->h;
    for (i = 0; i < arg0->n; i++) {
        r.y = Y(222) + i * Y(54) - 8;
        if (arg0->cur == i) {
            if (arg0->it[i].act == 0x3EA) {
                sprintf(D_80054B6C, D_8005B878, text_get_string(arg0->it[i].id), race_get_player_driver_name(race_get_current_turn() + 1));
                text_draw_string(1, D_80054B6C, X(134), Y(222) + i * Y(54), D_800D7198, 0x11);
            } else {
                text_draw_string(1, text_get_string(arg0->it[i].id), X(134), Y(222) + i * Y(54), D_800D7198, 0x11);
            }
            text_draw_string(0, text_get_string(arg0->it[i].id + 1), X(134), Y(222) + Y(17) + i * Y(54), D_800D7198, 0x11);
            gfx_draw_picture_part(menu_get_selected_line_picture(), &menu_get_selected_line_picture()->f1C, &r, D_800D7198, 0, 0);
        } else {
            if (arg0->it[i].act == 0x3EA) {
                sprintf(D_80054B6C, D_8005B878, text_get_string(arg0->it[i].id), race_get_player_driver_name(race_get_current_turn() + 1));
                text_draw_string(1, D_80054B6C, X(134), Y(222) + i * Y(54), D_800D719C, 0x11);
            } else {
                text_draw_string(1, text_get_string(arg0->it[i].id), X(134), Y(222) + i * Y(54), D_800D719C, 0x11);
            }
            text_draw_string(0, text_get_string(arg0->it[i].id + 1), X(134), Y(222) + Y(17) + i * Y(54), D_800D719C, 0x11);
            gfx_draw_picture_part(menu_get_plain_line_picture(), &menu_get_plain_line_picture()->f1C, &r, D_800D719C, 0, 0);
        }
    }
    text_set_unused_value(0);
}
