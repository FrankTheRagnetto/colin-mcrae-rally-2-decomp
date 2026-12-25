/* menu_open_language - Opens the language choice with the cursor on the current language; if none was ever chosen it starts on the first one and sets a countdown after which the menu moves on by itself. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s16 id; u8 p[18]; } Item;
typedef struct { u8 p[6]; s8 n; s8 cur; u8 q[12]; Item it[1]; } Menu;
typedef struct { s32 x0, x4, n, w[21], x60, x64, x68, x6C, x70; } St;
typedef struct { u8 p[4]; s16 x, y; } Scr;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern s32 D_80098844;
extern St D_8009B0EC;
u8 text_get_language(void);
s8 *text_to_lowercase(u8 *);
u8 *text_get_string(s32);
u8 *strcpy(u8 *, u8 *);
s32 menu_get_clock(void);
s32 text_measure_width(s32, u8 *);
Menu *menu_get_language_page(void);

void menu_open_language(s32 arg0) {
    s32 i, t;
    St *g;

    t = text_get_language();
    if (t == 6) {
        menu_get_language_page()->cur = 0;
        D_80098844 = 0x708;
    } else {
        menu_get_language_page()->cur = t;
    }
    g = &D_8009B0EC;
    g->x64 = menu_get_language_page()->cur;
    g->x68 = menu_get_language_page()->cur;
    g->x60 = D_80049A00->x * 24 / 640;
    g->n = menu_get_language_page()->n;
    g->x0 = 0;
    g->x4 = 0;
    for (i = 0; i < menu_get_language_page()->n; i++) {
        strcpy(D_80054B6C, text_get_string(menu_get_language_page()->it[i].id));
        text_to_lowercase(D_80054B6C);
        g->w[i] = text_measure_width(2, D_80054B6C);
    }
    g->x6C = menu_get_clock();
    g->x70 = arg0;
}
