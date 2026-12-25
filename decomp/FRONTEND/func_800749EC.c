/* menu_draw_arcade_track_select - Draws the page for choosing the track of a single arcade race: title, menu clock, the sliding strip of track names, and the facts of the highlighted track. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 p; s16 w, h; } Scr;
typedef struct { u8 *text; s16 id; s32 list; } Menu;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_80091974[];
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
void menu_draw_option_strip(Menu *, s32);
void menu_draw_path_step(s32, s32, u8 *, s32, u8 *);
void menu_draw_elapsed_time(void);
void menu_draw_arcade_track_info(Menu *);
s32 menu_draw_heading_trail(s32, s32, s32, s32, s32, u8 **, s32);
Menu *menu_get_arcade_track_strip(void);
Menu *menu_get_main_page(void);

static inline void title(Menu *m, u8 **list, s32 n, s32 last) {
    s32 x, y;
    u8 *col;

    x = D_80049A00->w * 24 / 640;
    y = D_80049A00->h * 46 / 480 + 6;
    if (m->list != 0 && m != menu_get_main_page()) {
        x = menu_draw_heading_trail(m->list, x, y, 0, n, list, last);
    }
    col = D_80091974;
    if (m->text != NULL) {
        strcpy(D_80054B6C, m->text);
    } else {
        strcpy(D_80054B6C, text_get_string(m->id));
    }
    menu_draw_path_step(x, y, col, 1, D_80054B6C);
}

void menu_draw_arcade_track_select(Menu *arg0) {
    u8 *list[2];

    list[0] = text_get_string(0x94);
    list[1] = text_get_string(0xCB);
    title(arg0, list, 2, 2);
    menu_draw_elapsed_time();
    menu_draw_option_strip(menu_get_arcade_track_strip(), 1);
    menu_draw_arcade_track_info(arg0);
}
