/* menu_draw_full_name_entry - Draws the screen where a player types the long name of the profile, up to 43 characters, on the same letter grid. Places not filled yet flicker with random letters. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s16 x, y, w, h; } RC;
typedef struct { s32 p; s16 w, h; } G;
typedef struct { u8 p[8]; s16 row; u8 pa; u8 col; u8 q[8]; } I;
typedef struct { u8 *str; s16 id; s8 u6, sel; s32 alt, uC; I it[1]; } M;
extern G *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B1EC[];
extern u8 D_8005B210[];
extern u8 D_80091974[];
extern u8 D_80091978[];
extern s8 D_800987B4[];
extern s8 D_800987C0[];
extern s8 D_800987CC[];
extern RC D_8009AA90;
extern u8 D_8009AAA0[];
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
s32 text_get_text_height(u8, u8 *);
void sprintf(u8 *, u8 *, ...);
u8 *text_get_string(s32);
s32 strlen(u8 *);
s32 rand(void);
void strcpy(u8 *, u8 *);
void menu_draw_box_outline(RC *, u8 *);
void menu_draw_elapsed_time(void);
void menu_draw_help_line(u8 *, s32);
u8 *menu_get_typed_secret_name(void);

static inline void title(M *arg0, u8 **strs, s32 n) {
    s32 x, y;
    u8 *col;

    x = D_80049A00->w * 24 / 640;
    y = D_80049A00->h * 46 / 480 + 6;
    if (arg0->alt != 0 && arg0 != menu_get_main_page()) {
        x = menu_draw_heading_trail(arg0->alt, x, y, 0, n, strs, n);
    }
    col = D_80091974;
    if (arg0->str) {
        strcpy(D_80054B6C, arg0->str);
    } else {
        strcpy(D_80054B6C, text_get_string(arg0->id));
    }
    menu_draw_path_step(x, y, col, 1, D_80054B6C);
}

void menu_draw_full_name_entry(M *arg0) {
    u8 buf[2];
    u8 *strs[2];
    s32 i, j, c, k;
    u8 font;
    u8 *col;

    strs[0] = D_8009AAA0;
    strs[1] = text_get_string(0x164);
    title(arg0, strs, 2);
    menu_draw_elapsed_time();
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 10; j++) {
            font = 2;
            switch (i) {
            case 0:
                sprintf(D_80054B6C, D_8005B210, D_800987B4[j]);
                break;
            case 1:
                sprintf(D_80054B6C, D_8005B210, D_800987C0[j]);
                break;
            case 2:
                if (D_800987CC[j] == '<') {
                    font = 1;
                    strcpy(D_80054B6C, text_get_string(0x128));
                } else if (D_800987CC[j] == '_') {
                    font = 1;
                    strcpy(D_80054B6C, text_get_string(0x129));
                } else {
                    sprintf(D_80054B6C, D_8005B210, D_800987CC[j]);
                }
                break;
            }
            if (j == arg0->it[arg0->sel].col && arg0->it[arg0->sel].row == i) col = D_80091974;
            else col = D_80091978;
            if (D_800987CC[j] == ' ' && i == 2) {
                D_8009AA90.x = D_80049A00->w * (j + 2) / 14;
                D_8009AA90.y = D_80049A00->h * (i + 4) / 8 - text_get_text_height(font, D_8005B1EC) / 2;
                D_8009AA90.w = D_80049A00->w / 14;
                D_8009AA90.h = text_get_text_height(font, D_8005B1EC) / 2;
                menu_draw_box_outline(&D_8009AA90, col);
            }
            text_draw_string(font, D_80054B6C, D_80049A00->w * (j + 2) / 14 + D_80049A00->w / 28, D_80049A00->h / 8 * (i + 4), col, 0x12);
        }
    }
    strcpy(D_80054B6C, menu_get_typed_secret_name());
    while (strlen(D_80054B6C) < 43) {
        D_80054B6C[strlen(D_80054B6C) + 1] = 0;
        c = rand(); D_80054B6C[strlen(D_80054B6C)] = c % 26 + 'a';
    }
    for (k = 0; k < 43; k++) {
        buf[0] = D_80054B6C[k];
        buf[1] = 0;
        if (k < strlen(menu_get_typed_secret_name())) col = D_80091974;
        else col = D_80091978;
        text_draw_string(1, buf, D_80049A00->w * (k + 3) / 48, D_80049A00->h / 4, col, 0x12);
    }
    menu_draw_help_line(text_get_string(0xE2), 1);
}
