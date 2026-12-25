/* menu_unlock_rally_rows - Decides which rallies can be picked in the rally list, from what has been won at each difficulty, and puts the cursor back on the last rally and stage used. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { u32 lo : 8; u32 a : 4; u32 b : 4; u32 c : 4; u32 hi : 12; } Cfg;
typedef struct { u32 id : 16; u32 on : 1; u32 pad : 15; s32 x4, x8, xC, x10; } Item;
typedef struct { u8 p[6]; s8 n; s8 cur; u8 q[12]; Item it[8]; } Menu;
u8 race_get_game_mode(void);
u8 race_get_difficulty(void);
Cfg *save_get_unlock_progress(void);
u8 save_is_secret_name_active(s32);
void menu_get_last_rally_and_stage(s32 *, s32 *);
Menu *menu_get_rally_page(void);
Menu *menu_get_stage_page(void);

void menu_unlock_rally_rows(void) {
    s32 x, y;
    Cfg *c;
    u32 n, i;

    c = save_get_unlock_progress();
    if (save_is_secret_name_active(13)) {
        n = 8;
    } else if (race_get_game_mode() == 3 || race_get_game_mode() == 2) {
        n = c->a;
        if (n < c->b) {
            n = c->b;
        }
        if (n < c->c) {
            n = c->c;
        }
    } else {
        switch (race_get_difficulty()) {
        case 0:
            n = c->a;
            break;
        case 1:
            n = c->b;
            break;
        case 2:
            n = c->c;
            break;
        }
    }
    for (i = 0; i < 8; i++) {
        if (i < n || (race_get_game_mode() != 1 && i < 4)) {
            menu_get_rally_page()->it[i].on = 1;
        } else {
            menu_get_rally_page()->it[i].on = 0;
        }
    }
    menu_get_last_rally_and_stage(&x, &y);
    menu_get_rally_page()->cur = x;
    menu_get_stage_page()->cur = y;
}
