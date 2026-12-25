/* menu_choose_rally - Stores the rally chosen and prepares its stage list: how many stages are open depends on the rallies unlocked at each difficulty; for a single rally it skips the list and goes on. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 b0 : 1; u32 b1 : 7; u32 f8 : 4; u32 f12 : 4; u32 f16 : 4; u32 r0 : 12; u32 a : 5; u32 b : 5; u32 c : 5; u32 r1 : 17; } Prog;
typedef struct { u8 pad[6]; s8 n, cur; } Menu;
extern s8 D_8009AF30[];
extern s8 D_8009AF3A;
u8 race_get_game_mode(void);
u8 race_get_difficulty(void);
Prog *save_get_unlock_progress(void);
u8 save_is_secret_name_active(s32);
u8 track_get_rally(void);
void trk_set_rally(u8);
void trk_set_stage(s32);
void menu_request_page(Menu *);
void menu_open_weather_choice(Menu *, s32, s32);
Menu *menu_get_start_race_page(void);
Menu *menu_get_stage_page(void);

static inline s32 has(Prog *p, s32 k) {
    s32 n = ((track_get_rally() + 1) >> 1) - 1;
    return ((k == 0 ? p->a : k == 1 ? p->b : p->c) >> n) & 1;
}

void menu_choose_rally(Menu *arg0, s32 arg1) {
    Prog *p;
    s32 i, n;

    trk_set_rally(arg0->cur);
    if (race_get_game_mode() == 2) menu_open_weather_choice(arg0, arg1, 0);
    if (race_get_game_mode() == 1) {
        trk_set_stage(0);
        menu_request_page(menu_get_start_race_page());
        return;
    }  {
    n = 1;
    p = save_get_unlock_progress();
    for (i = 0; i < 11; i++) D_8009AF30[i] = 1;
    if (save_is_secret_name_active(13)) {
        if (track_get_rally() & 1) {
            menu_get_stage_page()->n = i;
        } else {
            D_8009AF3A = -1;
            menu_get_stage_page()->n = 10;
        }
    } else {
        if (p->f8 >= track_get_rally() + 1) n = 4;
        if (p->f12 >= track_get_rally() + 1) n = 8;
        if (p->f16 >= track_get_rally() + 1 && p->b0) n = 10;
        for (i = n; i < 11; i++) D_8009AF30[i] = 0;
        if (race_get_game_mode() == 2) {
            switch (race_get_difficulty()) {
            case 0:
                for (i = 4; i < 10; i++) D_8009AF30[i] = 0;
                break;
            case 1:
                for (i = 8; i < 10; i++) D_8009AF30[i] = 0;
                break;
            }
        }
        if (track_get_rally() & 1) {
            if (((p->a >> (((track_get_rally() + 1) >> 1) - 1)) & 1) || ((p->b >> (((track_get_rally() + 1) >> 1) - 1)) & 1) || ((p->c >> (((track_get_rally() + 1) >> 1) - 1)) & 1)) {
                D_8009AF3A = 1;
            } else {
                D_8009AF3A = 0;
            }
            menu_get_stage_page()->n = 11;
        } else {
            D_8009AF3A = -1;
            menu_get_stage_page()->n = 10;
        }
    }
    if (menu_get_stage_page()->cur >= menu_get_stage_page()->n) {
        menu_get_stage_page()->cur = menu_get_stage_page()->n - 1;
    }
    menu_request_page(menu_get_stage_page());
    }
}
