/* menu_draw_loading_screen - Draws the loading screen text: the kind of race, the rally and stage, the best time with its owner, and each player's own best time there. After the championship it just says it is complete. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Scr;
typedef struct { char name[4]; u32 lo : 7; u32 time : 16; u32 hi : 9; } Best;
typedef struct { u8 pad0[0x654]; Best a[24][11]; u8 padE94[0x1210 - 0x654 - 24 * 88]; Best b[8][3]; } Save;
typedef struct { u8 lo : 7; u8 done : 1; u8 pad[3]; u32 time; } Lap;
typedef struct { u8 pad0[0x150]; Lap a[9][12]; u8 pad4B0[0xC]; Lap b[8][3]; } Player;
typedef struct { s32 v[8]; } Tab;
typedef union { s32 tab[8]; Tab tb; struct { s32 a; } t3[8]; struct { s32 a[3]; } t4[2]; s32 t2[2][3]; } U;
extern Scr *D_80049A00;
extern char D_80054B6C[];
extern Tab D_8005AF94;
extern char D_8005AFB4[], D_8005AFCC[], D_8005AFD0[], D_8005AFD8[], D_8005AFE8[];
extern s32 D_800D6BA4;
s32 text_draw_title_part(s32, s32, char *, s32);
u8 race_get_game_mode(void);
Save *save_get_records_table(void);
char *race_get_player_driver_name(u8);
u8 save_is_player_guest(u8);
Player *save_get_player_records(s32);
u8 track_get_rally(void);
u8 track_get_stage(void);
u8 race_get_arcade_level(void);
u8 race_get_arcade_race(void);
u8 race_get_view_count(void);
u8 race_is_championship_finale(void);
void text_to_lowercase(char *);
char *text_get_string(s32);
void strcpy(char *, char *);
void sprintf(char *, char *, ...);
void text_draw_string(s32, char *, s16, s16, s32 *, s32);
#define W(n) (D_80049A00->w * (n) / 640)
#define H(n) (D_80049A00->h * (n) / 480)
#define LINE (D_80049A00->h * 24 / 480)
#define LIN1 (D_80049A00->h * 24 / 480)
#define MU(k) (n + (k)) * LINE + 6
#define HEAD(s, f) text_draw_title_part(x, D_80049A00->h / 2, s, f)
#define TIME(t) sprintf(D_80054B6C, D_8005AFD8, (t) / 6000, (t) / 100 - (t) / 6000 * 60, (t) % 100)
#define PUT(s, px, dy) text_draw_string(0, s, W(px), H(422) - (u32)(dy), &D_800D6BA4, 0x24)


static __inline__ s32 idx(Tab *t, s32 i) { return t->v[i]; }
static __inline__ s32 at(s32 i, Tab *t) { return t->v[i]; }
static __inline__ s32 at2(u8 i, u8 j, Tab *t) { return t->v[i * 3 + j]; }
static __inline__ s32 at3(Tab *t) { return t->v[race_get_arcade_level() * 3 + race_get_arcade_race()]; }

static __inline__ void init(Tab *a, Tab *b) { *a = *b; }
void menu_draw_loading_screen(void) {
    s32 x, n, i;
    u32 t;

    x = W(30);
    if (race_is_championship_finale()) {
        HEAD(D_8005AFB4, 1);
        return;
    }
    switch (race_get_game_mode()) {
    case 0:
    case 1:
    case 2:
    case 3:
        x = HEAD(text_get_string(0x6B), 0);
        x = HEAD(text_get_string(0x41), 0);
        sprintf(D_80054B6C, D_8005AFCC, text_get_string(track_get_rally()));
        text_to_lowercase(D_80054B6C);
        x = HEAD(D_80054B6C, 0);
        if (track_get_stage() == 10) strcpy(D_80054B6C, text_get_string(0xBA));
        else sprintf(D_80054B6C, D_8005AFD0, text_get_string(0x40), track_get_stage() + 1);
        HEAD(D_80054B6C, 1);
        t = save_get_records_table()->a[track_get_rally()][track_get_stage()].time;
        TIME(t);
        PUT(D_80054B6C, 616, 6);
        n = 0;
        sprintf(D_80054B6C, D_8005AFCC, save_get_records_table()->a[track_get_rally()][track_get_stage()].name);
        PUT(D_80054B6C, 554, 6);
        PUT(text_get_string(0x6D), 616, LIN1 + 6);
        for (i = 0; i < race_get_view_count(); i++) {
            if (!save_is_player_guest(i)) {
                n++;
                if (save_get_player_records(i)->a[track_get_rally()][track_get_stage()].done) {
                    t = save_get_player_records(i)->a[track_get_rally()][track_get_stage()].time;
                    TIME(t);
                } else sprintf(D_80054B6C, D_8005AFE8);
                PUT(D_80054B6C, 616, MU(2));
                sprintf(D_80054B6C, D_8005AFCC, race_get_player_driver_name(i));
                PUT(D_80054B6C, 554, MU(2));
            }
        }
        if (n > 0) PUT(text_get_string(0x70), 616, MU(3));
        break;
    case 4:
        x = HEAD(text_get_string(0x6B), 0);
        x = HEAD(text_get_string(0x6F), 0);
        sprintf(D_80054B6C, D_8005AFCC, text_get_string(track_get_rally()));
        text_to_lowercase(D_80054B6C);
        HEAD(D_80054B6C, 1);
        break;
    case 5:
    case 6:
    case 7: {
        Tab tab;

        x = HEAD(text_get_string(0x6B), 0);
        x = HEAD(text_get_string(0x6C), 0);
        do { tab = D_8005AF94; } while (0);
        { s32 q = race_get_arcade_level() * 3 + race_get_arcade_race(); sprintf(D_80054B6C, D_8005AFCC, text_get_string(tab.v[q])); }
        text_to_lowercase(D_80054B6C);
        HEAD(D_80054B6C, 1);
        t = save_get_records_table()->b[race_get_arcade_level()][race_get_arcade_race()].time;
        TIME(t);
        PUT(D_80054B6C, 616, 6);
        n = 0;
        sprintf(D_80054B6C, D_8005AFCC, save_get_records_table()->b[race_get_arcade_level()][race_get_arcade_race()].name);
        PUT(D_80054B6C, 554, 6);
        PUT(text_get_string(0x6D), 616, LIN1 + 6);
        for (i = 0; i < race_get_view_count(); i++) {
            if (!save_is_player_guest(i)) {
                n++;
                if (save_get_player_records(i)->b[race_get_arcade_level()][race_get_arcade_race()].done) {
                    t = save_get_player_records(i)->b[race_get_arcade_level()][race_get_arcade_race()].time;
                    TIME(t);
                } else sprintf(D_80054B6C, D_8005AFE8);
                PUT(D_80054B6C, 616, MU(2));
                sprintf(D_80054B6C, D_8005AFCC, race_get_player_driver_name(i));
                PUT(D_80054B6C, 554, MU(2));
            }
        }
        if (n > 0) PUT(text_get_string(0x70), 616, MU(3));
        break;
    }
    }
}
