/* race_store_rally_result - Writes a player's final result for the whole rally into the latest results: total time, final place and championship points. */
typedef int s32; typedef unsigned int u32;
typedef struct { u32 a : 4; u32 b : 4; u32 c : 2; u32 rest : 22; s32 unk4; } Rec;
Rec *race_get_player_rally_result(s32);

void race_store_rally_result(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Rec *r = race_get_player_rally_result(arg0);

    if (r != 0) {
        r->unk4 = arg1;
        r->a = arg2;
        r->b = arg3;
        r->c = arg2;
        if (r->c >= 4) {
            r->c = 0;
        }
    }
}
