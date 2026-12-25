/* menu_open_arcade_players_page - When the arcade one-or-two-players page opens, presets five opponents, measures the row names and puts the cursor on the current number of players. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[6]; s8 n; s8 unk7; struct { u8 pad[0xC]; s16 id; u8 pad2[6]; } items[1]; } Menu;
typedef struct { u8 pad0[8]; s32 n; s32 w[24]; s32 unk6C; Menu *menu; } Work;
Work *menu_get_player_count_strip(void);
s32 menu_get_clock(void);
s32 race_get_player_count(void);

void menu_open_arcade_players_page(Menu *arg0) {
    Work *w;
    s32 i;

    race_set_rival_count(5);
    w = menu_get_player_count_strip();
    w->unk6C = menu_get_clock();
    w->menu = arg0;
    w->n = arg0->n;
    for (i = 0; i < arg0->n; i++) {
        w->w[i] = text_measure_width(2, text_get_string(arg0->items[i].id));
    }
    if ((u32)(race_get_player_count() & 0xFF) < 3U) {
        arg0->unk7 = race_get_player_count() - 1;
    } else {
        arg0->unk7 = 0;
    }
}
