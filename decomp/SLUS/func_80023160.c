/* race_store_stage_time - Writes the time a player has just set on a stage into that player's latest results, after refreshing which rally and stage it belongs to. */
typedef int s32;
extern void race_refresh_record_selection(s32 arg0, s32 arg1);
extern s32 *race_get_player_stage_time_slot(s32 arg0);
void race_store_stage_time(s32 arg0, s32 arg1, s32 arg2) {
    s32 *p;

    race_refresh_record_selection(arg0, arg1);
    p = race_get_player_stage_time_slot(arg0);
    if (p != 0) {
        *p = arg2;
    }
}
