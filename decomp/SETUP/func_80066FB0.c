/* menu_open_setup_part - Opens the part of the game before a stage: on a new rally it wipes car damage and set-ups and rolls new weather, then prepares repairs, screens, letters, texts and menus, and gives each player 60 minutes of repair time. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
extern s8 D_8005B498[];
extern s8 D_80075D8C;
extern s32 D_8007BF70;
extern s32 D_8007BF7C[];
extern s32 D_8007BF8C[];
u8 race_get_player_count(void);
u8 race_get_game_mode(void);
s32 track_get_rally(void);
s32 trk_get_prepared_rally(void);
void trk_set_prepared_rally(s8);
s32 track_get_stage(void);
void car_clear_carried_state(void);
void car_set_rally_default_setups(void);
void puts(s8 *);

void menu_set_sounds(s32, s32, s32, s32, s32);
void menu_set_sounds_enabled(s8);

void menu_open_setup_part(s32 arg0, u8 arg1) {
    s32 i, *p, *q, a, b;
    s32 lang; u8 n; s32 t;

    menu_set_sounds_enabled(0);
    menu_set_sounds(-1, -1, -1, -1, -1);
    D_8007BF70 = race_get_player_count();
    lang = (u8)track_get_rally(); 
    n = lang; if (n != ({ t = trk_get_prepared_rally(); t <<= 24; t >> 24; })) {
        puts(D_8005B498);
        if (race_get_game_mode() != 2) {
            race_generate_rally_weather();
        }
        car_set_rally_default_setups();
        car_clear_carried_state();
        trk_set_prepared_rally(lang);
    }
    car_copy_damage_for_repair();
    menu_load_car_setups();
    menu_build_setup_scene();
    snd_reset_service_sound_base();
    snd_setup_service_menu_sounds();
    text_register_setup_fonts();
    text_load_service_texts();
    menu_service_init();
    if (((t = race_get_game_mode()) == 0 || race_get_game_mode() == 1) && (track_get_stage() & 3)) {
        D_80075D8C = 0;
    } else {
        D_80075D8C = 1;
    }
    for (i = 0, a = 0x57E40, b = 0x3C, q = D_8007BF8C, p = D_8007BF7C; i < race_get_player_count(); q++, p++, i++) {
        *p = a;
        *q = b;
    }
    gfx_set_background_dimmed(1, 0xB1, 0xBB, 0xBD);
    gfx_present_frame();
    gfx_present_frame();
    sys_request_state_change(arg0, arg1, 0, 2);
}

