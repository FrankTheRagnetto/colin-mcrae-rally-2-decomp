/* menu_draw_new_record - Draws the page that names who has just set a new record, shown after the times only when a stage record was beaten. (a best reading, not sure) */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad0[4]; s16 w, h; u8 pad8[0x30]; u8 list[4]; } Scr;
extern Scr *D_80049A00;
extern struct { u32 a : 3; u32 mode : 7; u32 c : 22; } D_8004C660;
extern u8 D_80054B6C[];
extern u8 D_8005B868[];
extern u8 D_800D7198[];
extern u8 D_800D71A4[];
extern u8 D_800D71C0[];
extern Rect D_800DED5C;
s32 text_get_line_height(s32);
void text_set_unused_value(s32);
u8 *race_get_player_driver_name(s32);
u8 race_get_view_count(void);
void text_to_uppercase(u8 *);
u8 *text_get_string(s32);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
s32 race_find_place_of_car(s32);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
void sprintf();
void menu_draw_page_heading();

void menu_draw_new_record(void) {
    s32 best, who, i;
    u8 *s;

    best = 0x10;
    D_800DED5C.x = 0;
    D_800DED5C.y = 0;
    
    D_800DED5C.w = D_80049A00->w;
    
    D_800DED5C.h = D_80049A00->h;
     
    text_set_unused_value(0);
    gfx_draw_color_box(D_80049A00->list, &D_800DED5C, D_800D71A4, 0);
    gfx_draw_color_box(D_80049A00->list, &D_800DED5C, D_800D71A4, 0);
     who = -1;
    if (D_8004C660.mode == 5 || D_8004C660.mode == 6) {
        
        menu_draw_page_heading(D_80049A00->w * 30 / 640, D_80049A00->h * 242 / 480, text_get_string(0x49), 0);
        for (i = 0; i < race_get_view_count(); i++) {
            if (race_find_place_of_car(i) < best) {
                best = race_find_place_of_car(i);
                who = i;
            }
        }
        sprintf(D_80054B6C, D_8005B868, race_get_player_driver_name(who & 0xFF), text_get_string(0x4A));
        text_to_uppercase(D_80054B6C);
        text_draw_string(0, D_80054B6C, D_80049A00->w * 30 / 640, D_80049A00->h * 242 / 480 + text_get_line_height(0) + D_80049A00->h / 48, D_800D7198, 0x11);
    } else {
        menu_draw_page_heading(D_80049A00->w * 30 / 640, D_80049A00->h * 242 / 480, text_get_string(0x49), text_get_string(0x46), 0);
        sprintf(D_80054B6C, D_8005B868, D_800D71C0, text_get_string(0x4A));
        text_to_uppercase(D_80054B6C);
        text_draw_string(0, D_80054B6C, D_80049A00->w * 30 / 640, D_80049A00->h * 242 / 480 + text_get_line_height(0) + D_80049A00->h / 48, D_800D7198, 0x11);
    }
    text_set_unused_value(0);
}
