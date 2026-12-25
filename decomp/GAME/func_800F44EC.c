/* menu_draw_arcade_results_title - Draws the title line of the arcade result pages: the group letter, the track name and, on the points page, one more word, separated by thin bars. (a best reading, not sure) */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad0[4]; s16 w, h; u8 pad8[0x30]; u8 list[4]; } Scr;
typedef struct { u8 pad0[4]; } Menu;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern Menu *D_800D718C;
extern u8 D_800D7198[];
extern Rect D_800DED5C;
extern Menu D_800DEF34;
extern Menu D_800E0324;
s32 text_measure_width(s32, u8 *);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
u8 race_get_arcade_level(void);
u8 race_get_arcade_race(void);
void text_to_lowercase(u8 *);
void sprintf();
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
void menu_write_arcade_track_name(u8 *, s32);

#define BAR(s) \
    x += D_80049A00->w * 8 / 640 + text_measure_width(2, s); D_800DED5C.x = x; \
    D_800DED5C.y = D_80049A00->h * 37 / 480; \
    D_800DED5C.w = 2; \
    D_800DED5C.h = D_80049A00->h * 41 / 480; \
    gfx_draw_color_box(D_80049A00->list, &D_800DED5C, D_800D7198, 0); \
    x += D_80049A00->w * 8 / 640 + 2;

void menu_draw_arcade_results_title(Menu *arg0) {
    s32 x;
    u8 fl;
    u8 *s;

    x = D_80049A00->w * 30 / 640;
    if (arg0 == &D_800DEF34) {
        text_draw_string(2, text_get_string(0xAC), x, D_80049A00->h * 67 / 480, D_800D7198, 0x11);
        BAR(text_get_string(0xAC))
    }
    if (race_get_arcade_level() < 2) {
        
        s = text_get_string(0x43);
        sprintf(D_80054B6C, s, 0x62 - race_get_arcade_level());
        fl = 1;
        
    } else {
        fl = 0;
        sprintf(D_80054B6C, !race_get_arcade_race() ? text_get_string(5) : text_get_string(7));
        text_to_lowercase(D_80054B6C);
        
    }
    text_draw_string(2, D_80054B6C, x, D_80049A00->h * 67 / 480, D_800D7198, 0x11);
    if (fl) {
        BAR(D_80054B6C)
        menu_write_arcade_track_name(D_80054B6C, race_get_arcade_level() * 3 + race_get_arcade_race());
        text_to_lowercase(D_80054B6C);
        text_draw_string(2, D_80054B6C, x, D_80049A00->h * 67 / 480, D_800D7198, 0x11);
    }
    if (D_800D718C == &D_800E0324) {
        BAR(D_80054B6C)
        strcpy(D_80054B6C, text_get_string(0x8D));
        text_draw_string(2, D_80054B6C, x, D_80049A00->h * 67 / 480, D_800D7198, 0x11);
    }
}
