/* save_draw_service_card_dialog - Draws the memory card window: the frame, the message, and the two or three answers or the list of four save slots, with the chosen line in a different colour. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 unk0; s16 w; s16 h; u8 pad[0x30]; u8 ot[4]; } Screen;
extern Screen *D_80049A00;
extern u8 D_80054B6C[];
extern const Col D_8005AE40;
extern const Col D_8005AE44;
extern const Rect D_8005AE48;
extern u32 D_80074A5C;
extern s32 D_80074A60;
extern s32 D_80074A64;
extern s32 D_80074A90;
extern s32 D_80074A98;
extern u8 D_80074CA4[];
extern u8 D_80074CA8[];
extern u8 D_80074CED;
extern u8 *D_80078534;
extern u8 *D_80078538;
extern u8 *D_8007853C;
extern u8 *D_80078540;
extern u8 D_80078544[][0x80];
extern u8 *D_80078744[];
s32 text_get_text_height(s32, u8 *);
s32 text_get_line_height(s32);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
void menu_draw_box_border(Rect *, u8 *);
void text_draw_string(s32, u8 *, s16, s16, Col *, s32);
u8 *text_get_string(s32);
void sprintf();
void text_swap_button_names(u8 *, s32);
#define PRINT(s, y, c) text_draw_string(0, (s), 0x140, (y), (c), 0x12)

void save_draw_service_card_dialog(void) {
    Col on = D_8005AE40;
    Col off = D_8005AE44;
    Rect box = D_8005AE48;
    s32 h;
    s32 lh;
    s32 top;
    s32 y;
    s32 i;
    u8 *s;
    s32 y2;

    h = text_get_text_height(0, D_80078534);
    lh = text_get_line_height(0);
    top = (h - lh / 2) / 2;
    y2 = top + 0xEA;
    gfx_draw_color_box(D_80049A00->ot, &box, D_80074CA4, 1);
    menu_draw_box_border(&box, D_80074CA8);
    switch (D_80074A5C) {
    case 1:
        if (D_80074A90 == -1) {
            PRINT(D_80078534, y2 - h, &on);
            sprintf(D_80054B6C, text_get_string(0x11C));
            text_swap_button_names(D_80054B6C, D_80074A64);
            text_draw_string(0, D_80054B6C, D_80049A00->w / 2, top + 0x100, &on, 0x12);
        } else {
            PRINT(D_80078534, y2 - h / 2, &on);
        }
        break;
    case 2:
        PRINT(D_80078534, y2 - h, &on);
        if (D_80074A98 == 0) {
            PRINT(D_80078538, top + 0xF6, &on);
            PRINT(D_80078540, top + 0x106, &off);
        } else {
            PRINT(D_80078538, top + 0xF6, &off);
            PRINT(D_80078540, top + 0x106, &on);
        }
        break;
    case 3:
        PRINT(D_80078534, y2 - h, &on);
        if (D_80074A98 == 0) {
            PRINT(D_80078538, top + 0xF6, &on);
            PRINT(D_8007853C, top + 0x106, &off);
            PRINT(D_80078540, top + 0x116, &off);
        } else if (D_80074A98 == 1) {
            PRINT(D_80078538, top + 0xF6, &off);
            PRINT(D_8007853C, top + 0x106, &on);
            PRINT(D_80078540, top + 0x116, &off);
        } else {
            PRINT(D_80078538, top + 0xF6, &off);
            PRINT(D_8007853C, top + 0x106, &off);
            PRINT(D_80078540, top + 0x116, &on);
        }
        break;
    case 41:
        y = y2 - lh * 4;
        if (D_80074CED != 0) { sprintf(D_80054B6C, text_get_string(0x122), D_80074A60 + 1); } else { sprintf(D_80054B6C, text_get_string(0x123), D_80074A60 + 1); }
        PRINT(D_80054B6C, y, &on);
        y += lh * 3;
        for (i = 0; i < 5; i++) {
            if (D_80078744[i]) s = D_80078544[i]; else s = D_80078544[i];
            if (i == 4) {
                s = text_get_string(0x115);
                y += lh;
            }
            if (i == D_80074A98) {
                PRINT(s, y, &on);
            } else {
                PRINT(s, y, &off);
            }
            y += lh;
        }
        break;
    }
}
