/* menu_open_stage_list - Opens the list of stages of a rally: rows not yet unlocked are greyed out, and the width of each name is measured for the sliding title. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 id : 16; s32 off : 1; s32 rest : 15; s32 pad[4]; } Item;
typedef struct { u8 pad0[6]; s8 n, sel; u8 pad8[0xC]; Item it[12]; } Menu;
typedef struct { s32 unk0, unk4, n; s32 w[21]; s32 x, sel, old, unk6C; Menu *m; } Work;
typedef struct { u8 pad0[4]; s16 w, h; } Scr;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern s8 D_8009AF30[];
extern Work D_8009B3A4;
void text_to_lowercase(u8 *);
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
s32 menu_get_clock(void);
s32 text_measure_width(s32, u8 *);

static inline void reset(Work *w, s32 n) {
    w->unk0 = 0;
    w->unk4 = 0;
    w->n = n;
}

static inline void init(Work *w, Menu *m, s32 n) {
    w->m = m;
    reset(w, n);
}

void menu_open_stage_list(Menu *arg0) {
    s32 i;
    Work *w;

    for (i = 0; i < 12; i++) {
        if (D_8009AF30[i] == 1) {
            arg0->it[i].off = 1;
        } else {
            arg0->it[i].off = 0;
        }
    }
    w = &D_8009B3A4;
    w->unk6C = menu_get_clock();
    init(w, arg0, arg0->n);
    w->sel = arg0->sel;
    w->old = arg0->sel;
    w->x = D_80049A00->w * 24 / 640;
    reset(w, arg0->n);
    for (i = 0; i < arg0->n; i++) {
        strcpy(D_80054B6C, text_get_string(arg0->it[i].id));
        text_to_lowercase(D_80054B6C);
        w->w[i] = text_measure_width(2, D_80054B6C);
    }
}
