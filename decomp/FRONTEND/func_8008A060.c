/* menu_fill_arcade_car_list - When an arcade car page opens, lists only the cars the player owns, puts the cursor on the current one and measures the names for the scrolling list. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32;
typedef struct { s32 unk0; s16 w, h; } Scr;
typedef struct { s16 id; u8 b[0x12]; } Row;
typedef struct { u8 a[6]; s8 n; s8 sel; u8 b[12]; Row rows[21]; } Menu;
typedef struct { s32 unk0, unk4, n; s32 wd[21]; s32 x, unk64, unk68, unk6C; Menu *m; } W;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern s32 D_8009B530[];
extern u8 D_8009B588;
u8 race_get_player_count(void);
u8 race_get_game_mode(void);
u8 race_get_player_car(u8);
u8 save_is_car_available(s32, s32, s32);
void text_to_lowercase(u8 *);
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
W *menu_get_car_strip(void);
void menu_set_active_pad(s32);
s32 text_measure_width(s32, u8 *);

static inline s32 last(void) {
    return race_get_player_count() - 1;
}

void menu_fill_arcade_car_list(Menu *arg0) {
    s32 i;
    s32 n = 0;
    W *w;

    menu_set_active_pad(last() - D_8009B588);
    menu_get_car_strip()->m = arg0;
    arg0->sel = 0;
    for (i = 0; i < 21; i++) {
        if ((race_get_game_mode() == 7 || race_get_game_mode() == 5 || race_get_game_mode() == 6) &&
            save_is_car_available(last() - D_8009B588, i, 1)) {
            D_8009B530[n] = i;
            arg0->rows[n].id = i + 0x98;
            strcpy(D_80054B6C, text_get_string(arg0->rows[n].id));
            text_to_lowercase(D_80054B6C);
            menu_get_car_strip()->wd[n] = text_measure_width(2, D_80054B6C);
            if (i == race_get_player_car((u8)(race_get_player_count() - 1) - D_8009B588))
                arg0->sel = n;
            n++;
        }
    }
    arg0->n = n;
    w = menu_get_car_strip();
    w->x = (D_80049A00->w * 24) / 640;
    w->n = arg0->n;
    w->unk0 = 0;
    w->unk4 = 0;
    for (i = 0; i < arg0->n; i++) {
        strcpy(D_80054B6C, text_get_string(arg0->rows[i].id));
        text_to_lowercase(D_80054B6C);
        w->wd[i] = text_measure_width(2, D_80054B6C);
    }
}
