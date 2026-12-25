/* menu_open_player_count_page - Opens the page that asks how many players will take part: gets its sliding strip of one to four players ready and starts it on the current choice. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s16 id; u8 p[18]; } Item;
typedef struct { u8 p[6]; s8 n; s8 cur; u8 q[12]; Item it[1]; } Menu;
typedef struct { s32 x0, x4, n, w[22], x64, x68, x6C; Menu *m; } St;
extern u8 D_80054B6C[];
extern St D_8009B160;
s8 *text_to_lowercase(u8 *);
u8 *text_get_string(s32);
u8 *strcpy(u8 *, u8 *);
s32 menu_get_clock(void);
s32 text_measure_width(s32, u8 *);

void menu_open_player_count_page(Menu *m) {
    St *g = &D_8009B160;
    s32 i;

    g->x6C = menu_get_clock();
    g->m = m;
    g->n = m->n;
    for (i = 0; i < m->n; i++) {
        strcpy(D_80054B6C, text_get_string(m->it[i].id));
        text_to_lowercase(D_80054B6C);
        g->w[i] = text_measure_width(2, D_80054B6C);
    }
    g->x0 = 0;
    g->x4 = 0;
    g->x64 = m->cur;
    g->x68 = m->cur;
}
