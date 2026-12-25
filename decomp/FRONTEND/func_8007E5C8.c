/* menu_draw_arcade_track_records - Draws the records page for the eight arcade tracks: one line each with the best time and the name, car and gearbox of who set it. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 unk0; s16 w, h; u8 pad8[0x30]; u8 list[4]; } Scr;
typedef struct { u8 *text; s16 id; s8 n; s8 cur; void *list; } Menu;
typedef struct { s32 v[8]; } Ids;
typedef struct { u8 name[4]; u32 stage : 6; u32 gear : 1; u32 time : 16; u32 pad : 9; } Rec;
typedef struct { u8 pad[0x1210]; Rec rec[8][3]; } Save;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B134[];
extern u8 D_8005B3CC[];
extern u8 D_8005B3D0[];
extern const Ids D_8005B3D4;
extern u8 D_80091974[];
extern u8 D_80091978[];
extern u8 D_80091984[];
extern u8 D_80091990[];
extern Rect D_8009AA90;
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
u8 *car_get_model_name(s32);
Save *save_get_records_table(void);
void sprintf();
u8 *text_get_string(s32);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
void menu_draw_help_line(u8 *, s32);
void menu_draw_elapsed_time(void);
s32 menu_get_records_level(void);
#define X(n) (D_80049A00->w * (n) / 640)
#define Y(n) (D_80049A00->h * (n) / 480)

static inline void draw(Menu *arg0, u8 **strs, s32 k, s32 n) {
    s32 x, y;
    u8 *col;

    x = X(24);
    y = Y(46) + 6;
    if (arg0->list != 0 && arg0 != menu_get_main_page())
        x = menu_draw_heading_trail(arg0->list, x, y, 0, k, strs, n);
    col = D_80091974;
    if (arg0->text)
        strcpy(D_80054B6C, arg0->text);
    else
        strcpy(D_80054B6C, text_get_string(arg0->id));
    menu_draw_path_step(x, y, col, 1, D_80054B6C);
}

void menu_draw_arcade_track_records(Menu *arg0) {
    Ids ids;
    s32 i, y, t;
    Rec *r;

    menu_get_records_level();
    ids = D_8005B3D4;
    menu_draw_elapsed_time();
    draw(arg0, 0, 1, -1);
    D_8009AA90.x = X(30);
    D_8009AA90.y = Y(160) - Y(25);
    D_8009AA90.w = D_80049A00->w - X(30) * 2;
    D_8009AA90.h = Y(25);
    gfx_draw_color_box(D_80049A00->list, &D_8009AA90, D_80091984, 1);
    y = Y(160) + Y(19) - Y(25);
    text_draw_string(0, text_get_string(0x15C), X(130), y, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x153), X(210), y, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x154), X(345), y, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x155), X(470), y, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x15D), X(525), y, D_80091990, 0x12);
    D_8009AA90.x = X(30);
    D_8009AA90.y = Y(160);
    D_8009AA90.w = D_80049A00->w - X(30) * 2;
    D_8009AA90.h = 2;
    for (i = 0; i < 8; i++) {
        y = Y(160) + Y(19) + i * Y(25);
        r = &save_get_records_table()->rec[i / 3][i % 3];
        text_draw_string(1, text_get_string(ids.v[i] + 0x27), X(130), y, D_80091978, 0x12);
        text_draw_string(1, r->name, X(210), y, D_80091974, 0x12);
        text_draw_string(1, car_get_model_name(r->stage), X(345), y, D_80091974, 0x12);
        if (r->gear) {
            text_draw_string(1, D_8005B3CC, X(470), y, D_80091974, 0x12);
        } else {
            text_draw_string(1, D_8005B3D0, X(470), y, D_80091974, 0x12);
        }
        t = r->time;
        sprintf(D_80054B6C, D_8005B134, t / 6000, t / 100 - t / 6000 * 60, t % 100);
        text_draw_string(3, D_80054B6C, X(525), y, D_80091974, 0x12);
        D_8009AA90.y = Y(160) + (i + 1) * Y(25);
        gfx_draw_color_box(D_80049A00->list, &D_8009AA90, D_80091978, 0);
    }
    menu_draw_help_line(text_get_string(0x15B), 1);
}
