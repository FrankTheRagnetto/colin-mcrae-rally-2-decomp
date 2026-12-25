/* race_draw_rival_finish_order - Decides the order in which the computer rivals will finish the stage, from each one's skill for the conditions plus some luck. (a best reading, not sure) */
typedef int s32;
void race_score_drivers_for_conditions();
void race_rank_rival_drivers();

void race_draw_rival_finish_order(s32 arg0) {
    s32 buf[16];

    race_score_drivers_for_conditions(arg0, buf);
    race_rank_rival_drivers(buf);
}
