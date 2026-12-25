/* menu_unlock_arcade_races - When the arcade race page opens, lights the races already earned (three per level, plus two bonus races) and measures their names for the scrolling list. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u16 a, b; s16 w, h; } Mode;
typedef struct { s32 id : 16; u32 on : 1; u32 vis : 1; u32 hi : 14; u8 p[0x10]; } Item;
typedef struct { u8 *str; s16 id; s8 n; s8 sel; u8 p[0xC]; Item it[1]; } Menu;
typedef struct { u32 b0 : 2; u32 a : 2; u32 b : 2; u32 c : 2; u32 b8 : 12; u32 extra : 2; u32 hi : 10; } Prog;
typedef struct { s32 f0, f4, n; s32 h[21]; s32 x; u8 p[8]; s32 f6C; Menu *menu; } Ctx;
extern Mode *D_80049A00;
extern u8 D_80054B6C[];
u8 race_get_game_mode(void);
u8 race_get_difficulty(void);
Prog *save_get_unlock_progress(void);
u8 save_is_secret_name_active(s32);
u8 *text_to_lowercase(u8 *);
u8 *text_get_string(s32);
u8 *strcpy(u8 *, u8 *);
s32 text_measure_width(s32, u8 *);
s32 menu_get_clock(void);
Ctx *menu_get_arcade_track_strip(void);
Menu *menu_get_arcade_race_track_page(void);
Menu *menu_get_arcade_trial_track_page(void);
void menu_set_active_pad(s32);
void menu_unlock_arcade_races(Menu *arg0) {
    Ctx *c;
    Prog *p;
    s32 i, n, t;
    menu_set_active_pad(0);
    c = menu_get_arcade_track_strip();
    c->f6C = menu_get_clock();
    c->n = arg0->n;
    c->menu = arg0;
    for (i = 0; i < 8; i++) {
        menu_get_arcade_race_track_page()->it[i].on = 0;
        menu_get_arcade_trial_track_page()->it[i].on = 0;
    }
    p = save_get_unlock_progress();
    if (race_get_game_mode() == 7) {
        n = p->a * 3;
        t = p->b * 3;
        if (n < t) n = t;
        t = p->c * 3;
        if (n < t) n = t;
    } else {
        switch (race_get_difficulty()) {
        case 0: n = p->a * 3; break;
        case 1: n = p->b * 3; break;
        case 2: n = p->c * 3; break;
        }
    }
    for (i = 0; i < 6; i++) {
        if (i < n || save_is_secret_name_active(13)) {
            menu_get_arcade_race_track_page()->it[i].on = 1;
            menu_get_arcade_trial_track_page()->it[i].on = 1;
        } else {
            menu_get_arcade_race_track_page()->it[i].on = 0;
            menu_get_arcade_trial_track_page()->it[i].on = 0;
        }
    }
    if (race_get_game_mode() == 7) {
        c->n = 8;
        arg0->n = 8;
        if ((p->extra & 1) || save_is_secret_name_active(13)) menu_get_arcade_trial_track_page()->it[6].on = 1;
        if ((p->extra & 2) || save_is_secret_name_active(13)) menu_get_arcade_trial_track_page()->it[7].on = 1;
    } else if (race_get_difficulty() == 0) {
        c->n = 3;
        arg0->n = 3;
        for (i = n; i < c->n; i++) menu_get_arcade_race_track_page()->it[i].on = 0;
    } else {
        c->n = 8;
        arg0->n = 8;
        if ((p->extra & 1) || save_is_secret_name_active(13)) menu_get_arcade_race_track_page()->it[6].on = 1;
        if ((p->extra & 2) || save_is_secret_name_active(13)) menu_get_arcade_race_track_page()->it[7].on = 1;
    }
    c->x = D_80049A00->w * 24 / 640;
    c->n = arg0->n;
    c->f0 = 0;
    c->f4 = 0;
    for (i = 0; i < arg0->n; i++) {
        strcpy(D_80054B6C, text_get_string(arg0->it[i].id));
        text_to_lowercase(D_80054B6C);
        c->h[i] = text_measure_width(2, D_80054B6C);
    }
}
