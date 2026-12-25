/* menu_fill_position_box - Fills the little position box of one of the top six drivers in the rally tables with a solid colour. */
typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s16 x, y, w, h; u8 p8[0x30]; u8 list[4]; } Buf;
extern Buf *D_80049A00;
extern Col D_800D71A4;
extern Rect D_800DED5C;
extern s16 D_800E11D0;
u8 gfx_draw_color_box(void *, Rect *, Col *, s32);

void menu_fill_position_box(s32 arg0) {
    Col col;

    col = D_800D71A4;
    col.a = 0xFF;
    D_800DED5C.y = D_80049A00->h * 128 / 480 + D_80049A00->h * 52 / 480 * arg0 - D_800E11D0 - 1;
    D_800DED5C.h = D_80049A00->h * 165 / 480 - D_80049A00->h * 128 / 480 + 1;
    D_800DED5C.x = D_80049A00->w / 20;
    D_800DED5C.w = D_80049A00->w * 66 / 640 - D_80049A00->w / 20;
    gfx_draw_color_box(D_80049A00->list, &D_800DED5C, &col, 0);
}
