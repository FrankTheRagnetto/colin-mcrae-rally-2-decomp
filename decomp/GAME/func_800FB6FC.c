/* menu_draw_knockout_header - Writes the heading of the knockout tournament screen: a title, the round being played and the match number, with small dividing bars between them. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 unk0; s16 w; s16 h; u8 pad[0x30]; u8 ot[4]; } Screen;
typedef struct { u32 b0 : 3; u32 mode : 3; u32 b6 : 6; u32 num : 4; u32 b16 : 6; u32 last : 1; u32 b23 : 9; } Conf;
extern Screen *D_80049A00;
extern u8 D_80054B6C[];
extern void *D_800D724C;
extern s32 D_800D725C;
extern u8 D_800D7270[];
extern u8 D_800E1558[];
Conf *race_get_knockout_bracket(void);
u8 *text_get_string(s32);
void sprintf();
void text_to_lowercase(u8 *);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
s32 text_measure_width(s32, u8 *);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
void strcpy(u8 *, u8 *);
#define NEXT() { s32 left = x + 2; x = left + D_80049A00->w * 5 / 640; }
#define PRINT(s) text_draw_string(2, (s), x, D_80049A00->h * 57 / 480, D_800D7270, 0x11)

void menu_draw_knockout_header(void) {
    Rect full = { 0, 0, D_80049A00->w, D_80049A00->h };
    Rect r = { 0, D_80049A00->h * 27 / 480, 2, D_80049A00->h * 41 / 480 };
    Conf *conf;
    s32 mode;
    s32 x;

    conf = race_get_knockout_bracket();
    mode = conf->mode;
    x = D_80049A00->w * 30 / 640;
    sprintf(D_80054B6C, text_get_string(0x7C));
    text_to_lowercase(D_80054B6C);
    PRINT(D_80054B6C);
    x += D_80049A00->w * 5 / 640 + text_measure_width(2, D_80054B6C);
    r.x = x;
    gfx_draw_color_box(D_80049A00->ot, &r, D_800D7270, 0);
    NEXT();
    switch (mode) {
    case 1:
        sprintf(D_80054B6C, text_get_string(0x4B), 1);
        break;
    case 2:
        strcpy(D_80054B6C, text_get_string(0x4C));
        break;
    case 3:
        strcpy(D_80054B6C, text_get_string(0x4D));
        break;
    case 4:
        strcpy(D_80054B6C, text_get_string(0x4E));
        break;
    }
    text_to_lowercase(D_80054B6C);
    PRINT(D_80054B6C);
    if (D_800D724C == D_800E1558) {
        if (D_800D725C >= 2 && D_800D725C <= 5) {
            x += D_80049A00->w * 5 / 640 + text_measure_width(2, D_80054B6C);
            r.x = x;
            r.y = D_80049A00->h * 27 / 480;
            r.w = 2;
            r.h = D_80049A00->h * 41 / 480;
            gfx_draw_color_box(D_80049A00->ot, &r, D_800D7270, 0);
            NEXT();
            if (D_800D725C == 3 || conf->last) {
                sprintf(D_80054B6C, text_get_string(0x4F), conf->num);
            } else {
                sprintf(D_80054B6C, text_get_string(0x4F), conf->num + 1);
            }
            PRINT(D_80054B6C);
        }
    } else {
        x += D_80049A00->w * 5 / 640 + text_measure_width(2, D_80054B6C);
        r.x = x;
        r.y = D_80049A00->h * 27 / 480;
        r.w = 2;
        r.h = D_80049A00->h * 41 / 480;
        gfx_draw_color_box(D_80049A00->ot, &r, D_800D7270, 0);
        NEXT();
        PRINT(text_get_string(0x7B));
    }
}
