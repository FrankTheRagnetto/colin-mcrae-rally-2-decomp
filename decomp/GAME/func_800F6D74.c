/* hud_draw_versus_names - Writes the two opponents' names, one against the other, on the screen of a two-car race or a knockout match. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u16 a, b; s16 w, h; } Mode;
typedef struct { u32 a : 5; u32 b : 5; u32 c : 22; } Pair;
extern Mode *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B8D4[];
extern u8 D_8005B8D8[];
extern u8 D_800D7238[];
u8 race_get_game_mode(void);
u8 race_is_taking_turns(void);
s8 ai_get_computer_driver(u8);
u8 race_is_knockout_human_duel(void);
u8 race_get_view_count(void);
u8 *text_to_lowercase(u8 *);
void sprintf(u8 *, u8 *, ...);
u8 *text_get_string(s32);
u8 race_get_current_turn(void);
void text_draw_title_part(s32, s32, u8 *, s32);
void hud_draw_message(u8 *, u8 *, s32, s32, s32, s32);
void race_write_competitor_name(s32);
u8 race_has_rally_rival_times(void);
Pair *race_get_knockout_match(void);
s32 race_get_head_to_head_driver(u8, s32);
void race_get_knockout_short_name(Pair *, s32);
void race_get_knockout_driver_name(Pair *, s32);
static inline u8 known(void) {
    if (race_get_view_count() < 2 || race_is_taking_turns() || race_get_game_mode() == 4) {
        if (race_is_knockout_human_duel()) return 1;
        return 0;
    }
    return 1;
}
void hud_draw_versus_names(u8 arg0, s32 arg1) {
    u8 a[0x20];
    u8 b[0x20];
    if (known() && arg1 != 0) return;
    if (race_get_game_mode() == 4) {
        if (ai_get_computer_driver(race_get_knockout_match()->a) == -1) race_get_knockout_short_name(race_get_knockout_match(), 0);
        else race_get_knockout_driver_name(race_get_knockout_match(), 0);
        sprintf(a, D_8005B8D4, text_to_lowercase(D_80054B6C));
        if (ai_get_computer_driver(race_get_knockout_match()->b) == -1) race_get_knockout_short_name(race_get_knockout_match(), 1);
        else race_get_knockout_driver_name(race_get_knockout_match(), 1);
        sprintf(b, D_8005B8D4, text_to_lowercase(D_80054B6C));
    } else if (race_has_rally_rival_times()) {
        race_write_competitor_name(race_get_head_to_head_driver(race_get_current_turn(), 0));
        sprintf(a, D_8005B8D4, text_to_lowercase(D_80054B6C));
        race_write_competitor_name(race_get_head_to_head_driver(race_get_current_turn(), 1));
        sprintf(b, D_8005B8D4, text_to_lowercase(D_80054B6C));
    } else {
        return;
    }
    sprintf(D_80054B6C, D_8005B8D8, a, text_get_string(0x75), b);
    if (arg0) text_draw_title_part(D_80049A00->w * 24 / 640, D_80049A00->h * 24 / 480, D_80054B6C, 1);
    else hud_draw_message(D_80054B6C, D_800D7238, arg1, 1, D_80049A00->w * 24 / 640, D_80049A00->h * 24 / 480);
}
