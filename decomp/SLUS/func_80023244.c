/* race_store_championship_result - Writes a player's final championship place and points into the latest results, and sets the total championship time to zero. */
typedef int s32; typedef unsigned int u32;
typedef struct { u32 lo : 4; u32 kind : 2; u32 id : 8; u32 rest : 18; s32 unk4; } Slot;
Slot *race_get_player_results(s32);

void race_store_championship_result(s32 arg0, s32 arg1, s32 arg2) {
    Slot *p = race_get_player_results(arg0);

    if (p != 0) {
        p->unk4 = 0;
        p->id = arg2;
        p->lo = arg1;
        p->kind = arg1;
        if (p->kind >= 4) {
            p->kind = 0;
        }
    }
}
