/* ai_slow_recorded_rival - Makes a recorded rival beatable by freezing it for one tick every so often, up to a set number of times. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { u8 pad[0xAA4]; s16 unkAA4; s16 unkAA6; u8 pad2[0x76]; u8 unkB1E; } C;
extern C *D_800DE5D0;
extern C *D_800DE5D4;
extern s8 D_800DE838[];
u8 race_get_game_mode(void);
s8 ai_get_computer_driver(u8);
u8 race_is_super_special_stage(void);
u8 race_is_championship_finale(void);
u8 replay_is_playing(u8);
s32 ai_get_rival_slowdown_interval(void);
s32 ai_get_rival_slowdown_count(void);

void ai_slow_recorded_rival(void) {
    C *c;
    u8 found;
    s32 i;

    if (race_is_championship_finale()) {
        c = D_800DE5D0;
        c->unkB1E = 0;
        if (!replay_is_playing(0)) {
            c->unkB1E = 1;
        }
    } else {
        found = 0;
        for (i = 0; i < 2; i++) {
            if (race_get_game_mode() == 4 && D_800DE838[i] == -1) {
                found = 1;
            } else if (race_is_super_special_stage() && ai_get_computer_driver(i) != -1) {
                found = 1;
            }
        }
        if (found) {
            c = D_800DE5D4;
            c->unkB1E = 0;
            if (c->unkAA4 < ai_get_rival_slowdown_count() && replay_is_playing(1)) {
                c->unkAA6++;
                if (c->unkAA6 >= ai_get_rival_slowdown_interval()) {
                    c->unkAA6 = 0;
                    c->unkB1E = 1;
                    c->unkAA4++;
                }
            }
        }
    }
}
