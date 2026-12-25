/* menu_draw_pause_main - Draws the main pause menu over a darkened race, highlighting the chosen row and hiding the vibration row if the controller cannot vibrate. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u16 a, b; s16 w, h; } Mode;
typedef struct { u8 p[0x38]; s32 f38; } G;
typedef struct { s16 x, y, w, h; } R;
typedef struct { u8 *str; s16 id; u8 p[0xE]; } Item;
typedef struct { u8 *str; s16 id; s8 n; s8 sel; u8 p[8]; Item it[1]; } Menu;
typedef struct { u8 p[0x1C]; R r; } Spr;
extern Mode *D_80049A00;
extern u8 D_800D6B5C[], D_800D6B60[], D_800D6B74[];
extern u8 D_800D6B78;
extern Spr *D_800DA1F4;
extern Spr *D_800DA1F8;
void text_set_unused_value(s32);
u8 pad_can_vibrate(u8);
u8 *text_get_string(s32);
u8 gfx_draw_color_box(s32 *, R *, u8 *, s32);
void gfx_draw_picture_part(Spr *, R *, R *, u8 *, s32, s32);
void menu_draw_pause_title(void);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
#define G38 (&((G *)D_80049A00)->f38)
void menu_draw_pause_main(Menu *arg0) {
    R r;
    u8 on;
    s32 i;
    s32 y;
    u8 *a, *b;
    on = pad_can_vibrate(D_800D6B78) > 0;
    r.x = 0;
    r.y = 0;
    r.w = D_80049A00->w;
    r.h = D_80049A00->h;
    text_set_unused_value(0);
    gfx_draw_color_box(G38, &r, D_800D6B74, 0);
    gfx_draw_color_box(G38, &r, D_800D6B74, 0);
    menu_draw_pause_title();
    r.x = D_80049A00->w * 109 / 640;
    r.w = D_800DA1F4->r.w;
    r.h = D_800DA1F4->r.h;
    y = D_80049A00->h * 170 / 480;
    if (on) y -= 28;
    for (i = 0; i < arg0->n; i++) {
        r.y = y - 8;
        if (on || i != 2) {
            if (arg0->it[i].str != NULL) {
                b = arg0->it[i].str;
                a = b;
            }
            else {
                a = text_get_string(arg0->it[i].id);
                b = text_get_string(arg0->it[i].id + 1);
            }
            if (arg0->sel == i) {
                text_draw_string(1, a, D_80049A00->w * 134 / 640, y, D_800D6B5C, 17);
                text_draw_string(0, b, D_80049A00->w * 134 / 640, D_80049A00->h * 17 / 480 + y, D_800D6B5C, 17);
                gfx_draw_picture_part(D_800DA1F4, &D_800DA1F4->r, &r, D_800D6B5C, 0, 0);
            } else {
                text_draw_string(1, a, D_80049A00->w * 134 / 640, y, D_800D6B60, 17);
                text_draw_string(0, b, D_80049A00->w * 134 / 640, D_80049A00->h * 17 / 480 + y, D_800D6B60, 17);
                gfx_draw_picture_part(D_800DA1F8, &D_800DA1F8->r, &r, D_800D6B60, 0, 0);
            }
            y += D_80049A00->h * 54 / 480;
        }
    }
    text_set_unused_value(0);
}
