/* race_refresh_record_selection - Notes which rally and stage, or which arcade group and race, is being driven, so that times are filed under the right heading. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 a, b, c, d, e, f; } S; extern S D_80050584; u8 track_get_rally(); u8 race_is_arcade(); u8 race_get_arcade_race(); u8 race_get_arcade_level(); u8 track_get_stage();

void race_refresh_record_selection(void) {
    D_80050584.c = track_get_rally();
    if (race_is_arcade()) {
        D_80050584.d = race_get_arcade_race();
        D_80050584.f = race_get_arcade_level();
        return;
    }
    D_80050584.d = track_get_stage();
}
