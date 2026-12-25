/* menu_unlock_arcade_levels - When the arcade level page opens, lights the groups of races already earned at the chosen difficulty and puts the cursor on the last one used. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 a:2; u32 b:2; u32 c:2; u32 d:2; u32 e:24; } Cfg;
typedef struct { u32 lo:16; u32 on:1; u32 hi:15; u8 pad[0x10]; } Row;
typedef struct { u8 p0[6]; s8 f6; s8 f7; u8 p8[0xC]; Row rows[2]; } Menu;
u8 race_get_difficulty(void);
Cfg *save_get_unlock_progress(void);
u8 save_is_secret_name_active(s32);
u8 race_get_arcade_level(void);
Menu *menu_get_arcade_group_page(void);

void menu_unlock_arcade_levels(void) {
    Cfg *c;
    u32 n, i;

    c = save_get_unlock_progress();
    switch (race_get_difficulty()) {
    case 0:
        n = c->b;
        break;
    case 1:
        if (save_is_secret_name_active(0xD)) {
            n = 2;
        } else {
            n = c->c;
        }
        break;
    case 2:
        if (save_is_secret_name_active(0xD)) {
            n = 2;
        } else {
            n = c->d;
        }
        break;
    }
    for (i = 0; i < 2; i++) {
        if (i < n) {
            menu_get_arcade_group_page()->rows[i].on = 1;
        } else {
            menu_get_arcade_group_page()->rows[i].on = 0;
        }
    }
    menu_get_arcade_group_page()->f7 = race_get_arcade_level();
    if (menu_get_arcade_group_page()->f7 >= menu_get_arcade_group_page()->f6) {
        menu_get_arcade_group_page()->f7 = menu_get_arcade_group_page()->f6 - 1;
    }
}
