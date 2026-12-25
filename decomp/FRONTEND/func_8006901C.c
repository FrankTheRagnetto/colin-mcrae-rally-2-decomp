/* menu_draw_main_screen - Draws the main menu: elapsed time, heading, sliding row of choices and a moving pattern of letters, with extra moving pictures on two of the choices. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 p; s16 w, h; } G;
typedef struct { u8 p[8]; s16 v; u8 q[10]; } I;
typedef struct { u8 *str; s16 id; s8 u6, sel; s32 alt, uC; I it[1]; } M;
extern G *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_80091974[];
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
void menu_draw_elapsed_time(void);
M *menu_get_main_page(void);
s32 menu_draw_heading_trail(s32, s32, s32, s32, s32, s32, s32);
void menu_draw_path_step(s32, s32, u8 *, s32, u8 *);
void menu_draw_main_strip(M *, s32, u8 *);
void menu_draw_letter_line(void);
void menu_draw_single_runner(void);
void menu_draw_arcade_trails(void);

void menu_draw_main_screen(M *arg0) {
    s32 x, y;
    u8 *col;
    s32 m;

    menu_draw_elapsed_time();
    x = D_80049A00->w * 24 / 640;
    y = D_80049A00->h * 46 / 480 + 6;
    m = -1;
    if (arg0->alt != 0 && arg0 != menu_get_main_page()) {
        x = menu_draw_heading_trail(arg0->alt, x, y, 0, m, 0, m);
    }
    col = D_80091974;
    if (arg0->str != NULL) {
        strcpy(D_80054B6C, arg0->str);
    } else {
        strcpy(D_80054B6C, text_get_string(arg0->id));
    }
    menu_draw_path_step(x, y, col, 1, D_80054B6C);
    menu_draw_main_strip(arg0, 1, text_get_string(0x173));
    menu_draw_letter_line();
    if (arg0->it[arg0->sel].v == 1) {
        menu_draw_single_runner();
    }
    if (arg0->it[arg0->sel].v == 2) {
        menu_draw_arcade_trails();
    }
}
