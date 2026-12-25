/* menu_draw_heading_trail - Draws the trail of headings at the top of a menu screen, one word per menu the player came through, and tells where the next word must start. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct Item { u8 *text; s16 id; s16 p6; struct Item *up; } Item;
extern u8 D_80054B6C[];
extern u8 D_80091974[];
extern u8 D_80091978[];
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
Item *menu_get_main_page(void);
s32 menu_draw_path_step(s32, s32, u8 *, s32, u8 *);

s32 menu_draw_heading_trail(Item *a, s32 x, s32 y, u8 on, s32 depth, u8 **names, s32 n) {
    s32 m = n;
    u8 *col;

    if (depth > 0 || depth == -1) {
        if (a->up != 0 && a != menu_get_main_page()) {
            if (!on) m = n - 1;
            if (depth == -1) x = menu_draw_heading_trail(a->up, x, y, 0, depth, names, m);
            else x = menu_draw_heading_trail(a->up, x, y, 0, depth - 1, names, m);
        }
        col = on ? D_80091974 : D_80091978;
        if (names != 0 && n > 0 && !on) {
            strcpy(D_80054B6C, names[n - 1]);
        } else if (a->text != 0) {
            strcpy(D_80054B6C, a->text);
        } else {
            strcpy(D_80054B6C, text_get_string(a->id));
        }
        do { x = menu_draw_path_step(x, y, col, on, D_80054B6C); } while (0);
    }
    return x;
}
