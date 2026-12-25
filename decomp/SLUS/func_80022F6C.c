/* race_count_stage_win - Adds one to a player's count of stages won in this rally if they finished the stage in first place. */
typedef unsigned int u32; typedef int s32;
typedef struct { u32 b0 : 10; u32 b10 : 4; u32 b14 : 18; } Flags;
extern Flags *race_get_player_rally_result(s32 arg0);
void race_count_stage_win(s32 arg0, s32 arg1) {
    Flags *p = race_get_player_rally_result(arg0);

    if (p != 0 && arg1 == 0) {
        p->b10++;
    }
}
