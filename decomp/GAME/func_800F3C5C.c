/* menu_draw_duel_split_times - Draws the result page of a challenge match: the names of the two drivers side by side, each with the time of every section and the total. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[4]; s16 w, h; } Scr;
typedef struct { u32 a : 5; u32 b : 5; u32 c : 22; } Duel;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B83C[];
extern Duel *D_800D7194;
extern u8 D_800D7198[];
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
s8 ai_get_computer_driver(u8);
u8 *race_get_player_driver_name(u8);
u8 *race_get_rival_driver_name(s8);
void sprintf();
u8 *text_get_string(s32);
u8 race_get_current_turn(void);
s32 race_get_split_time(s32, s32);
s32 race_get_finish_time(s32);
s32 race_get_final_split_number(void);
void text_format_race_time(s32, u8 *);

void menu_draw_duel_split_times(void) {
    u8 name[2][20];
    s32 i, j, x, y;
    u8 *s;

    if (ai_get_computer_driver(D_800D7194->a) == -1 && ai_get_computer_driver(D_800D7194->b) == -1) {
        sprintf(name[0], race_get_player_driver_name(race_get_current_turn() + D_800D7194->a));
        sprintf(name[1], race_get_player_driver_name(race_get_current_turn() + D_800D7194->b));
    } else if (ai_get_computer_driver(D_800D7194->a) == -1) {
        sprintf(name[0], race_get_player_driver_name(race_get_current_turn() + D_800D7194->a));
        sprintf(name[1], race_get_rival_driver_name(ai_get_computer_driver(D_800D7194->b)));
    } else {
        sprintf(name[0], race_get_player_driver_name(race_get_current_turn() + D_800D7194->b));
        sprintf(name[1], race_get_rival_driver_name(ai_get_computer_driver(D_800D7194->a)));
    }
    for (i = 0; i < 2; i++) {
        x = D_80049A00->w * 30 / 640 + D_80049A00->w * 358 / 640 * i;
        text_draw_string(1, text_get_string(0x89), x, D_80049A00->h * 230 / 480, D_800D7198, 0x11);
        sprintf(D_80054B6C, text_get_string(0x9B), name[i]);
        text_draw_string(1, D_80054B6C, x, D_80049A00->h * 230 / 480 - D_80049A00->h * 30 / 480, D_800D7198, 0x11);
        text_draw_string(1, text_get_string(0x8A), x, D_80049A00->h * 230 / 480 + race_get_final_split_number() * 30 * D_80049A00->h / 480 + D_80049A00->h * 25 / 480, D_800D7198, 0x11);
        x = D_80049A00->w * 177 / 640 + D_80049A00->w * 358 / 640 * i;
        for (j = 0; j < race_get_final_split_number(); j++) {
            text_format_race_time(race_get_split_time(i, j + 1) - race_get_split_time(i, j), D_80054B6C);
            text_draw_string(1, D_80054B6C, x, D_80049A00->h * 230 / 480 + D_80049A00->h * 30 / 480 * j, D_800D7198, 0x11);
        }
        sprintf(D_80054B6C, D_8005B83C, race_get_finish_time(i) / 6000, race_get_finish_time(i) / 100 % 60, race_get_finish_time(i) % 100);
        text_draw_string(1, D_80054B6C, x, D_80049A00->h * 230 / 480 + D_80049A00->h * 30 / 480 * j + D_80049A00->h * 25 / 480, D_800D7198, 0x11);
    }
}
