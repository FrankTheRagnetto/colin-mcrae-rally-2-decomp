/* race_check_session_best_lap - Tells whether a player's lap is the fastest since the stage was loaded, and if so remembers it as the new one to beat. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u32 D_800505FC;

s32 race_check_session_best_lap(s32 arg0, M2C_UNK arg1) {
    u32 temp_v1;
    void *temp_v0;

    temp_v0 = race_get_player_results(arg1);
    if ((temp_v0 + 0x20) != 0) {
        temp_v1 = M2C_FIELD(temp_v0, u32 *, 0x20);
        if (temp_v1 < (u32) D_800505FC) {
            D_800505FC = temp_v1;
            return 1;
        }
    }
    return 0;
}
