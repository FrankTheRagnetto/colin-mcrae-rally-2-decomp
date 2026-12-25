/* menu_draw_pause_options - Draws the options page of the pause menu, where the split-screen layout and the speed unit are picked from choices written side by side. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad[0x1C]; Rect r; } Spr;
typedef struct { s32 p0; s16 w, h; u8 pad[0x30]; u8 env[4]; } Scr;
typedef struct { s32 p0; s32 id : 16; u32 b16 : 1; u32 show : 1; u32 b18 : 14; s16 type; u8 n, cur; s32 pC, p10; } Item;
typedef struct { s32 p0; s16 p4; s8 n, sel; s32 p8, pC; Item it[1]; } Menu;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_800D6B5C[];
extern u8 D_800D6B60[];
extern u8 D_800D6B74[];
extern Spr *D_800DA1F4;
extern Spr *D_800DA1F8;
extern Rect D_800DA1FC;
s32 text_measure_width(u8, u8 *);
void text_draw_string(u8, u8 *, s16, s16, u8 *, s32);
void text_set_unused_value(s32);
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
void gfx_draw_picture_part(Spr *, Rect *, Rect *, u8 *, s32, s32);
void menu_draw_pause_title(void);

void menu_draw_pause_options(Menu *arg0) {
    u8 *strs[4];
    s32 i, j, x;
    s32 f1, f2;
    u8 two, rev;
    u8 *a, *b, *col;
    Spr *spr;
    s32 y = D_80049A00->h * 170 / 480;

    D_800DA1FC.x = 0;
    D_800DA1FC.y = 0;
    D_800DA1FC.w = D_80049A00->w;
    D_800DA1FC.h = D_80049A00->h;
    text_set_unused_value(0);
    gfx_draw_color_box(D_80049A00->env, &D_800DA1FC, D_800D6B74, 0);
    gfx_draw_color_box(D_80049A00->env, &D_800DA1FC, D_800D6B74, 0);
    menu_draw_pause_title();
    D_800DA1FC.x = D_80049A00->w * 109 / 640;
    D_800DA1FC.w = D_800DA1F4->r.w;
    D_800DA1FC.h = D_800DA1F4->r.h;
    D_800DA1FC.y = D_80049A00->h * 170 / 480 - 8;
    for (i = 0; i < arg0->n; i++) {
        if (arg0->it[i].show) {
            a = text_get_string(arg0->it[i].id);
            b = text_get_string(arg0->it[i].id + 1);
            if (arg0->sel == i) {
                col = D_800D6B5C;
                spr = D_800DA1F4;
                f1 = 1;
                f2 = 0;
            } else {
                col = D_800D6B60;
                spr = D_800DA1F8;
                f1 = 1;
                f2 = 0;
            }
            gfx_draw_picture_part(spr, &spr->r, &D_800DA1FC, col, 0, 0);
            two = 1;
            switch (arg0->it[i].type) {
            case 1:
                strs[0] = text_get_string(arg0->it[i].id);
                rev = 0;
                strs[1] = text_get_string(arg0->it[i].id + 1);
                break;
            case 2:
                for (j = 0; j < arg0->it[i].n; j++) strs[j] = text_get_string(j + 0xA0);
                rev = 0;
                break;
            case 4:
                for (j = 0; j < arg0->it[i].n; j++) strs[j] = text_get_string(j + 0x9E);
                rev = 0;
                break;
            case 0:
                rev = 0;
                break;
            default:
                two = 0;
                strs[0] = text_get_string(arg0->it[i].id);
                break;
            }
            strcpy(D_80054B6C, text_get_string(arg0->it[i].id));
            x = D_80049A00->w * 134 / 640;
            text_draw_string(f1, a, x, y, col, 0x11);
            if (two) text_draw_string(f2, b, x, y + D_80049A00->h * 17 / 480, col, 0x11);
            for (j = 0; j < arg0->it[i].n; j++) {
                if (arg0->it[i].cur == j) {
                    col = D_800D6B5C;
                    f1 = 1;
                } else {
                    col = D_800D6B60;
                    f1 = 1;
                }
                x += D_80049A00->w * 10 / 640 + text_measure_width(f1, D_80054B6C);
                if (rev) {
                    text_draw_string(f1, strs[1 - j], x, y, col, 0x11);
                    strcpy(D_80054B6C, strs[1 - j]);
                } else {
                    text_draw_string(f1, strs[j], x, y, col, 0x11);
                    strcpy(D_80054B6C, strs[j]);
                }
            }
            D_800DA1FC.y += D_80049A00->h * 54 / 480;
            y += D_80049A00->h * 54 / 480;
        }
    }
    text_set_unused_value(0);
}
