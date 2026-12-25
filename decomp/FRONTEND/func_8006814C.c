/* menu_draw_player_path - Draws the heading at the top of a screen in three steps: a fixed title, the first player's name and the name of the current page. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { u8 p[4]; s16 x, y; } Scr;
typedef struct { s32 x0; s16 id; } Arg;
extern Scr *D_80049A00;
extern u8 D_80091974[];
extern u8 D_80091978[];
extern u8 D_8009ACF8[];
void *race_get_player_driver_name(s32);
u8 *text_get_string(s32);
u8 *strcpy(u8 *, u8 *);

void menu_draw_player_path(Arg *arg0) {
    u8 *s[3];
    s32 x, y, i;
    u8 last;
    u8 *col;
    u8 **p;

    s[0] = text_get_string(0x165);
    s[1] = race_get_player_driver_name(0);
    s[2] = text_get_string(arg0->id);
    p = s;
    y = D_80049A00->y * 46 / 480 + 6;
    x = D_80049A00->x * 24 / 640;
    for (i = 0; i < 3; i++) {
        last = i == 2;
        col = last ? D_80091974 : D_80091978;
        strcpy(D_8009ACF8, p[i]);
        x = menu_draw_path_step(x, y, col, last, D_8009ACF8);
    }
}
