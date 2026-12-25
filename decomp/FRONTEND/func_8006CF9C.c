/* menu_draw_initials_entry - Draws the screen where a player types a three-letter name: a grid of letters with delete and confirm, and the three letters on top. Places not filled yet flicker with random letters. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 unk0; s16 w; s16 h; u8 pad[0x30]; u8 ot[4]; } Screen;
typedef struct { u8 pad0[8]; s16 id; u8 max; u8 cur; u8 padC[8]; } Item;
typedef struct { u8 *title; s16 titleId; s8 count; s8 cur; s32 unk8; s32 unkC; Item items[1]; } Menu;
typedef struct { u8 *a; u8 *b; } Lines;
extern Screen *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B1EC[];
extern u8 D_8005B210[];
extern u8 D_80091974[];
extern u8 D_80091978[];
extern s8 D_800987B4[];
extern s8 D_800987C0[];
extern s8 D_800987CC[];
extern Lines D_8009A828;
extern Rect D_8009AA90;
extern u8 D_8009AAA0[];
extern u8 D_8009AAE1;
u8 menu_get_edited_player(void);
u8 save_is_player_guest(u8);
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
void menu_draw_elapsed_time(void);
void sprintf();
s32 text_get_text_height(u8, u8 *);
void menu_draw_box_outline(Rect *, u8 *);
void text_draw_string(u8, u8 *, s16, s16, u8 *, s32);
u8 *race_get_player_driver_name(u8);
s32 strlen(u8 *);
s32 rand(void);
void menu_draw_help_line(u8 *, s32);

static inline void Title(Menu *m, s32 x, s32 y, u8 *col) {
    if (m->title != 0) {
        strcpy(D_80054B6C, m->title);
    } else {
        strcpy(D_80054B6C, text_get_string(m->titleId));
    }
    menu_draw_path_step(x, y, col, 1, D_80054B6C);
}

static inline void Head(Menu *m, s32 x, s32 y, Lines *l, s32 n) {
    if (m->unk8 != 0 && m != menu_get_main_page()) {
        x = menu_draw_heading_trail(m->unk8, x, y, 0, n, l, n);
    }
    Title(m, x, y, D_80091974);
}

void menu_draw_initials_entry(Menu *m) {
    u8 ch[2];
    u8 name[8];
    s32 x;
    s32 y;
    s32 i;
    s32 j;
    s32 k;
    u8 *col;
    u8 size;

    D_8009A828.a = D_8009AAA0;
    if (D_8009AAE1 != 0) {
        D_8009A828.b = text_get_string(save_is_player_guest(menu_get_edited_player()) ? 0xCE : 0x164);
    }
    x = D_80049A00->w * 24 / 640;
    y = D_80049A00->h * 46 / 480 + 6;
    Head(m, x, y, &D_8009A828, 2);
    menu_draw_elapsed_time();
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 10; j++) {
            size = 2;
            switch (i) {
            case 0:
                sprintf(D_80054B6C, D_8005B210, D_800987B4[j]);
                break;
            case 1:
                sprintf(D_80054B6C, D_8005B210, D_800987C0[j]);
                break;
            case 2:
                if (D_800987CC[j] == '<') {
                    size = 1;
                    strcpy(D_80054B6C, text_get_string(0x128));
                } else if (D_800987CC[j] == '_') {
                    size = 1;
                    strcpy(D_80054B6C, text_get_string(0x129));
                } else {
                    sprintf(D_80054B6C, D_8005B210, D_800987CC[j]);
                }
                break;
            }
            if (j == m->items[m->cur].cur && m->items[m->cur].id == i) {
                col = D_80091974;
            } else {
                col = D_80091978;
            }
            if (D_800987CC[j] == ' ' && i == 2) {
                D_8009AA90.x = D_80049A00->w * (j + 2) / 14;
                D_8009AA90.y = D_80049A00->h * (i + 4) / 8 - text_get_text_height(size, D_8005B1EC) / 2;
                D_8009AA90.w = D_80049A00->w / 14;
                D_8009AA90.h = text_get_text_height(size, D_8005B1EC) / 2;
                menu_draw_box_outline(&D_8009AA90, col);
            }
            text_draw_string(size, D_80054B6C, D_80049A00->w * (j + 2) / 14 + D_80049A00->w / 28, D_80049A00->h * (i + 4) / 8, col, 0x12);
        }
    }
    if (D_8009AAE1 != 0) {
        strcpy(D_80054B6C, race_get_player_driver_name(menu_get_edited_player()));
        strcpy(name, race_get_player_driver_name(menu_get_edited_player()));
    } else {
        sprintf(D_80054B6C, D_8005B1EC);
        sprintf(name, D_8005B1EC);
    }
    while (strlen(D_80054B6C) < 3) {
        s32 r;

        D_80054B6C[strlen(D_80054B6C) + 1] = 0;
        r = rand();
        D_80054B6C[strlen(D_80054B6C)] = r % 26 + 'a';
    }
    for (k = 0; k < 3; k++) {
        ch[0] = D_80054B6C[k];
        ch[1] = 0;
        if (k < strlen(name)) {
            col = D_80091974;
        } else {
            col = D_80091978;
        }
        text_draw_string(2, ch, D_80049A00->w / 2 + D_80049A00->w * (k - 1) / 14, D_80049A00->h / 4, col, 0x12);
    }
    menu_draw_help_line(text_get_string(0xE2), 1);
}
