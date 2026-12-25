/* menu_draw_rally_notes - Writes four lines of text about the rally at the bottom left of the stage page, a different set for each country. (a best reading, not sure) */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s16 a, b, w, h; } G;
extern G *D_80049A00;
extern s32 D_80077CF8[];
extern s32 D_80077D00[];
u8 *text_get_string(s32);
void text_draw_typed(s32, s32, s32, u8 *, s16, s16, s32 *, s32 *, s32);

void menu_draw_rally_notes(s32 arg0) {
    s32 i, y;
    s16 x = D_80049A00->w * 28 / 640;

    y = 0x19A;
    for (i = 0; i < 4; i++, y += 14) {
        text_draw_typed(5, 5, 1, text_get_string(arg0 * 4 + i + 0xD5), x, y * D_80049A00->h / 480 - 10, D_80077CF8, D_80077D00, 0x11);
    }
}
