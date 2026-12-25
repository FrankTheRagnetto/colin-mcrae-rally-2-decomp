/* race_check_session_best_stage - Tells whether a player's stage time is the best since the stage was loaded, and if so remembers it as the new one to beat; a new best can become the ghost. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
extern u32 D_800505FC;
u32 *race_get_player_stage_time_slot(s32);

s32 race_check_session_best_stage(s32 arg0, s32 arg1) {
    u32 *p;
    u32 t;

    race_get_player_results(arg1);
    p = race_get_player_stage_time_slot(arg1);
    if (p != NULL) {
        t = *p;
        if (t < D_800505FC) {
            D_800505FC = t;
            return 1;
        }
    }
    return 0;
}
