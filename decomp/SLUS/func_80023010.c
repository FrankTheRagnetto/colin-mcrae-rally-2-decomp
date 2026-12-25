/* race_add_rally_to_championship_tally - Adds a finished rally to a player's championship tally: its time to the total and, for the top three, one more first, second or third place. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 unk0; s32 unk4; u8 unk8[3]; } Rec;
Rec *race_get_player_results(s32);

void race_add_rally_to_championship_tally(s32 arg0, s32 arg1, s32 arg2) {
    Rec *r;

    r = race_get_player_results(arg0);
    if (r != 0) {
        r->unk4 += arg1;
        if (arg2 < 3) {
            r->unk8[arg2]++;
        }
    }
}
