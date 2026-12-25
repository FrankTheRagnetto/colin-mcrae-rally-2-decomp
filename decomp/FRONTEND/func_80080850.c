/* menu_open_weather_choice - After a stage is chosen, offers the kinds of weather possible in that rally, up to three plus a first row that leaves it to the game; night stages and the special stage skip the choice. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x; u32 on : 1; u32 r : 15; s16 y; u8 b[0xE]; } Row;
typedef struct { u8 a[6]; s8 n; s8 sel; u8 b[12]; Row rows[4]; } Menu;
s32 track_get_start_time_of_day(void);
u8 track_get_stage(void);
s32 *trk_get_weather_choices(void);
s32 trk_get_weather_choice_count(void);
void trk_list_rally_weathers(void);
void menu_request_page(void *);
void menu_set_sounds_enabled(s32);
void race_set_fixed_weather(s32, s32);
Menu *menu_get_start_race_page(void);
Menu *menu_get_weather_page(void);

void menu_open_weather_choice(s32 arg0, s32 arg1, u8 arg2) {
    s32 n, i, h;
    s32 *t;

    trk_list_rally_weathers();
    n = trk_get_weather_choice_count();
    t = trk_get_weather_choices();
    race_set_fixed_weather(0, 0);
    menu_get_weather_page()->rows[0].x = 0x13F;
    menu_get_weather_page()->rows[0].y = -1;
    menu_get_weather_page()->rows[0].on = arg2;
    if ((track_get_start_time_of_day() & 0xFFFF) >= 0x834) {
        race_set_fixed_weather(1, 2);
        menu_get_weather_page()->n = 0;
        menu_set_sounds_enabled(0);
        menu_request_page(menu_get_start_race_page());
        menu_set_sounds_enabled(1);
    } else if (track_get_stage() == 10) {
        race_set_fixed_weather(1, 0);
        menu_get_weather_page()->n = 0;
        menu_set_sounds_enabled(0);
        menu_request_page(menu_get_start_race_page());
        menu_set_sounds_enabled(1);
    } else {
        menu_set_sounds_enabled(arg2);
        menu_request_page(menu_get_weather_page());
        menu_set_sounds_enabled(1);
        if (n < 4) {
            menu_get_weather_page()->n = n + 1;
            for (i = 0; i < n; i++) {
                menu_get_weather_page()->rows[i + 1].x = t[i] + 0x140;
                menu_get_weather_page()->rows[i + 1].y = t[i];
                menu_get_weather_page()->rows[i + 1].on = arg2;
            }
        } else {
            menu_get_weather_page()->n = 4;
            h = n / 2;
            menu_get_weather_page()->rows[1].x = t[0] + 0x140;
            menu_get_weather_page()->rows[1].y = t[0];
            menu_get_weather_page()->rows[1].on = arg2;
            menu_get_weather_page()->rows[2].x = t[h] + 0x140;
            menu_get_weather_page()->rows[2].on = arg2;
            menu_get_weather_page()->rows[2].y = t[h];
            menu_get_weather_page()->rows[3].x = t[n - 1] + 0x140;
            menu_get_weather_page()->rows[3].y = t[n - 1];
            menu_get_weather_page()->rows[3].on = arg2;
        }
    }
}
