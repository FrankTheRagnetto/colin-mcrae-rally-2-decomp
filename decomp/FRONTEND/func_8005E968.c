/* save_draw_card_dialog - Draws the memory card window: a message, a question with two or three answers, or the list of four saved games plus cancel, with the chosen line highlighted. */
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { u8 pad0[4]; s16 w, h; u8 pad8[0x30]; u8 list[4]; } Scr;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern Col D_8005AEB4;
extern Col D_8005AEB8;
extern Rect D_8005AEBC;
extern u32 D_80090AB0;
extern s32 D_80090AB4;
extern s32 D_80090AB8;
extern s32 D_80090AE4;
extern s32 D_80090AEC;
extern Col D_80090CF8;
extern Col D_80090CFC;
extern u8 D_80090D41;
extern u8 *D_8009A570;
extern u8 *D_8009A574;
extern u8 *D_8009A578;
extern u8 *D_8009A57C;
extern u8 D_8009A580[][0x80];
extern u8 *D_8009A780[];
void text_draw_string(s32, u8 *, s16, s16, Col *, s32);
s32 text_get_text_height(s32, u8 *);
s32 text_get_line_height(s32);
void text_swap_button_names(u8 *, s32);
void sprintf();
u8 *text_get_string(s32);
void gfx_draw_color_box(u8 *, Rect *, Col *, s32);
void menu_draw_box_outline(Rect *, Col *);

void save_draw_card_dialog(void) {
    Col on = D_8005AEB4;
    Col off = D_8005AEB8;
    Rect r = D_8005AEBC;
    s32 h, line, y, i, yy, top, off2;
    u8 *s, **slot;

    h = text_get_text_height(1, D_8009A570);
    line = text_get_line_height(1);
    y = (h - line / 2) / 2;
gfx_draw_color_box(D_80049A00->list, &r, &D_80090CF8, 1);    top = y + 0xEA;
    menu_draw_box_outline(&r, &D_80090CFC);
    switch (D_80090AB0) {
    case 1:
        if (D_80090AE4 == -1) {
            text_draw_string(1, D_8009A570, 0x140, top - h, &on, 0x12);
            sprintf(D_80054B6C, text_get_string(0x10A));
            text_swap_button_names(D_80054B6C, D_80090AB8);
            text_draw_string(1, D_80054B6C, D_80049A00->w / 2, y + 0x100, &on, 0x12);
        } else {
            text_draw_string(1, D_8009A570, 0x140, top - h / 2, &on, 0x12);
        }
        break;
    case 2:
        text_draw_string(1, D_8009A570, 0x140, top - h, &on, 0x12);
        if (D_80090AEC == 0) {
            text_draw_string(1, D_8009A574, 0x140, y + 0xF6, &on, 0x12);
            text_draw_string(1, D_8009A57C, 0x140, y + 0x106, &off, 0x12);
        } else {
            text_draw_string(1, D_8009A574, 0x140, y + 0xF6, &off, 0x12);
            text_draw_string(1, D_8009A57C, 0x140, y + 0x106, &on, 0x12);
        }
        break;
    case 3:
        text_draw_string(1, D_8009A570, 0x140, top - h, &on, 0x12);
        if (D_80090AEC == 0) {
            text_draw_string(1, D_8009A574, 0x140, y + 0xF6, &on, 0x12);
            text_draw_string(1, D_8009A578, 0x140, y + 0x106, &off, 0x12);
            text_draw_string(1, D_8009A57C, 0x140, y + 0x116, &off, 0x12);
        } else if (D_80090AEC == 1) {
            text_draw_string(1, D_8009A574, 0x140, y + 0xF6, &off, 0x12);
            text_draw_string(1, D_8009A578, 0x140, y + 0x106, &on, 0x12);
            text_draw_string(1, D_8009A57C, 0x140, y + 0x116, &off, 0x12);
        } else {
            text_draw_string(1, D_8009A574, 0x140, y + 0xF6, &off, 0x12);
            text_draw_string(1, D_8009A578, 0x140, y + 0x106, &off, 0x12);
            text_draw_string(1, D_8009A57C, 0x140, y + 0x116, &on, 0x12);
        }
        break;
    case 41:
        yy = top - line * 4;
        if (D_80090D41 != 0) {
            sprintf(D_80054B6C, text_get_string(0x110), D_80090AB4 + 1);
        } else {
            sprintf(D_80054B6C, text_get_string(0x111), D_80090AB4 + 1);
        }
        text_draw_string(1, D_80054B6C, 0x140, yy, &on, 0x12);
        yy += line * 3;
        for (i = 0; i < 5; i++) {
if (D_8009A780[i] != 0) s = D_8009A580[i]; else s = D_8009A580[i];
            if (i == 4) {
                s = text_get_string(0x103);
                yy += line;
            }
            if (i == D_80090AEC) text_draw_string(1, s, 0x140, yy, &on, 0x12); else text_draw_string(1, s, 0x140, yy, &off, 0x12);
            yy += line;
        }
        break;
    }
}
