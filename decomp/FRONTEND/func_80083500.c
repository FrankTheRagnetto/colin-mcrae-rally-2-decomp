/* menu_open_weather_list - Opens the list where the player chooses the weather for the stage: makes every row selectable and measures each name for the sliding title. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 id : 16; u32 on : 1; u32 pad : 15; s32 x4, x8, xC, x10; } Item;
typedef struct { u8 p[6]; s8 n; s8 cur; u8 q[12]; Item it[1]; } Menu;
typedef struct { s32 x0, x4, n, w[21], x60, x64, x68, x6C; Menu *m; } St;
typedef struct { u8 p[4]; s16 x, y; } Scr;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern St D_8009B48C;
s8 *text_to_lowercase(u8 *);
u8 *text_get_string(s32);
u8 *strcpy(u8 *, u8 *);
s32 menu_get_clock(void);
s32 text_measure_width(s32, u8 *);

void menu_open_weather_list(Menu *m) {
    s32 i;
    St *g;

    for (i = 0; i < m->n; i++) {
        m->it[i].on = 1;
    }
    g = &D_8009B48C;
    g->x6C = menu_get_clock();
    g->n = m->n;
    g->m = m;
    g->x60 = D_80049A00->x * 24 / 640;
    g->n = m->n;
    g->x0 = 0;
    g->x4 = 0;
    for (i = 0; i < m->n; i++) {
        strcpy(D_80054B6C, text_get_string(m->it[i].id));
        text_to_lowercase(D_80054B6C);
        g->w[i] = text_measure_width(2, D_80054B6C);
    }
}
