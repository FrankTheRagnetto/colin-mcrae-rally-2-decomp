/* menu_draw_credits - Rolls the credits up the screen: 88 lines in two columns, in the player's language, starting again from the bottom when the last line has gone. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct { u16 a, b; u16 w; s16 h; } G;
extern G *D_80049A00;
extern s32 D_80091974[];

extern u8 D_800919B4[];
extern s32 D_800987F8;
extern u8 D_800987FC;
extern s32 D_8009A930[];
extern u8 D_8009B584;
s32 text_get_line_height(u8);
u8 text_get_language(void);
void menu_restart_credits_scroll(s32, s32);
s32 menu_get_credits_start_offset(void);
void text_draw_string(s32, void *, s16, s16, void *, s32);

void menu_draw_credits(void) {
    u8 done = 1;
    s32 i, y;
    s32 t, off, f; u8 *q;

    if (D_8009B584 != 0) {
        D_8009B584 = 0;
        D_800987F8 = 0;
    }
    if (D_800987FC != 0) {
        D_800987F8 += 2;
    }
    D_800987FC = D_800987FC == 0;
    for (i = 0; i < 0x58; i++) {
        y = menu_get_credits_start_offset() + text_get_line_height(2);
        t = D_80049A00->h + 1;
        y += t + i * 0x28;
        y -= D_800987F8;
        D_8009A930[i] = y;
        if (y < D_80049A00->h + 0x64 && y >= -0x63) {
            off = i << 6;
            text_draw_string(2, (u8 *)(text_get_language() * 0x1600 + (s32)(q = D_800919B4 + off)), ((s16)D_80049A00->w / 2) - 0xA, (s16)((u16)D_8009A930[i] & 0xFFFE), D_80091974, 0x14);
            text_draw_string(2, (u8 *)(text_get_language() * 0x1600 + (s32)q + 0x20), ((s16)D_80049A00->w / 2) + 0xA, (s16)((u16)D_8009A930[i] & 0xFFFE), D_80091974, 0x11);
        }
        if (D_8009A930[i] >= -9) {
            done = 0;
        }
    }
    if (done) {
        menu_restart_credits_scroll(0, 0);
        D_800987F8 = 0;
    }
}
