/* hud_pick_nearby_places - Chooses which three places of the stage ranking to show at the last checkpoint: the player's own with the one ahead and the one behind, or the nearest three at either end of the table. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 unk0; s32 unk4; s32 track; u8 padC[0x3C]; } Ghost;
typedef struct { s32 a, b, c; } Win;
extern Ghost D_800E1200[];
extern Win D_800E1480[];
u8 race_has_rally_rival_times(void);
u8 race_get_current_turn(void);
s32 race_get_player_position_at_split(s32, s32);
s32 race_get_split_time_count(s32);

void hud_pick_nearby_places(s32 arg0) {
    s32 n;

    if (D_800E1200[arg0].track != 0) {
        if (race_has_rally_rival_times()) {
            n = race_get_player_position_at_split(arg0 + race_get_current_turn(), D_800E1200[arg0].track);
        } else {
            n = 0xF;
        }
        if (n > 0) {
            if (n < race_get_split_time_count(D_800E1200[arg0].track) - 1) {
                D_800E1480[arg0].a = n - 1;
                D_800E1480[arg0].b = n;
                D_800E1480[arg0].c = n + 1;
            } else {
                D_800E1480[arg0].a = n - 2;
                D_800E1480[arg0].b = n - 1;
                D_800E1480[arg0].c = n;
            }
        } else {
            D_800E1480[arg0].a = n;
            D_800E1480[arg0].b = n + 1;
            D_800E1480[arg0].c = n + 2;
        }
    }
}
