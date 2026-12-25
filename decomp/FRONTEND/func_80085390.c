/* menu_open_arcade_race_options - Fills in the options page of a single arcade race when it opens: number of laps, then the number of rivals, or the catch-up help switch if two people play. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32;
typedef struct { u8 p0[0x10]; s16 x10; s8 count; s8 val; } Item;
typedef struct { u8 p0[7]; s8 sel; Item items[2]; } Menu;
s32 race_get_saved_laps(void);
u8 race_get_player_count(void);
u8 race_is_catch_up_help_on(void);
s32 race_get_saved_rival_count(void);

void menu_open_arcade_race_options(Menu *arg0) {
    arg0->items[0].val = race_get_saved_laps() - 1;
    if (race_get_player_count() == 2) {
        arg0->items[1].x10 = 2;
        arg0->items[1].val = 0;
        arg0->items[1].count = 2;
        if (race_is_catch_up_help_on()) {
            arg0->items[1].val = 1;
        } else {
            arg0->items[1].val = 0;
        }
    } else {
        arg0->items[1].x10 = 1;
        arg0->items[1].count = 5;
        arg0->items[1].val = race_get_saved_rival_count() - 1;
    }
    arg0->sel = 2;
}
