/* menu_scroll_to_best_player - When a results table opens, scrolls it so that the best placed human player is among the rows on screen. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 a[0x1B]; u8 n; } M;
extern M D_800DF2D4, D_800DF674, D_800DF844, D_800DFBE4;
u8 race_get_player_count(void);
s32 race_get_championship_points(s32);
s32 race_get_rally_place(s32);
s32 race_get_player_competitor_number(s32);
s32 race_get_player_stage_position(s32);

void menu_scroll_to_best_player(M *arg0) {
    s32 lo = 16;
    s32 hi = 0;
    s32 i;

    if (arg0 == &D_800DF674 || arg0 == &D_800DF844) {
        for (i = 0; i < race_get_player_count(); i++) {
            if (race_get_rally_place(15 - i) < lo)
                lo = race_get_rally_place(15 - i);
        }
    }
    if (arg0 == &D_800DF2D4) {
        for (i = 0; i < race_get_player_count(); i++) {
            if (race_get_player_stage_position(i) < lo)
                lo = race_get_player_stage_position(i);
        }
    }
    if (arg0 == &D_800DFBE4) {
        for (i = 0; i < race_get_player_count(); i++) {
            if (race_get_championship_points(race_get_player_competitor_number(i)) > hi) {
                hi = race_get_championship_points(race_get_player_competitor_number(i));
                lo = race_get_rally_place(race_get_player_competitor_number(i));
            }
        }
    }
    if (lo >= 6)
        arg0->n = lo - 5;
    if (arg0->n > 10)
        arg0->n = 10;
}
