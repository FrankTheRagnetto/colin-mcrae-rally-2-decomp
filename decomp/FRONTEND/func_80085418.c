/* menu_open_duel_options - Fills in the options page of a two-driver race when it opens: the winning rule, its number (laps, time gap or laps to lead) and the switch for the help given to the car behind. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[7]; s8 type; s16 id; u8 count; u8 value; u8 padC[8]; } Item;
typedef struct { u8 pad0[6]; s8 count; s8 cur; u8 pad8[8]; Item item[3]; } Menu;
extern s32 D_800A1B04;
u8 race_is_catch_up_help_on(void);
u32 race_get_duel_rule(void);
s32 race_get_saved_laps(void);
s32 race_get_saved_duel_time_gap(void);
s32 race_get_saved_duel_laps_led(void);

void menu_open_duel_options(Menu *arg0) {
    D_800A1B04 = race_get_duel_rule();
    arg0->item[0].value = race_get_duel_rule();
    switch (race_get_duel_rule()) {
    case 0:
        arg0->item[1].value = race_get_saved_laps() - 1;
        arg0->item[1].count = 10;
        arg0->item[1].id = 4;
        break;
    case 1:
        arg0->item[1].value = race_get_saved_duel_time_gap() - 1;
        arg0->item[1].count = 10;
        arg0->item[1].id = 6;
        break;
    case 2:
        arg0->item[1].value = race_get_saved_duel_laps_led() - 1;
        arg0->item[1].count = 10;
        arg0->item[1].id = 5;
        break;
    }
    if (race_is_catch_up_help_on()) {
        arg0->item[2].value = 1;
    } else {
        arg0->item[2].value = 0;
    }
    arg0->cur = 3;
}
