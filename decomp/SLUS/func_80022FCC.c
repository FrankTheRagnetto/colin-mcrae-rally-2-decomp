/* race_reset_championship_tally - Clears a player's championship tally, that is the total time and the number of first, second and third places, before the first rally is added. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void race_reset_championship_tally(void) {
    s32 var_v1;
    void *temp_v0;
    void *var_v0;

    temp_v0 = race_get_player_results();
    if (temp_v0 != NULL) {
        M2C_FIELD(temp_v0, s32 *, 4) = 0;
        var_v1 = 2;
        var_v0 = temp_v0 + 2;
        do {
            M2C_FIELD(var_v0, s8 *, 8) = 0;
            var_v1 -= 1;
            var_v0 -= 1;
        } while (var_v1 >= 0);
    }
}
