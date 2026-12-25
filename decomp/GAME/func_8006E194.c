/* race_is_shared_results_stage - Says whether two or more players are on screen and the race has reached its closing full-screen stage, after the finish, so only one shared view is drawn. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 a; u8 *p; } O;
s32 race_get_view_count(void);
O *race_get_state_table(void);

u8 race_is_shared_results_stage(void) {
    u8 r = 0;

    if ((u8)race_get_view_count() >= 2) {
        r = *race_get_state_table()->p == 8;
    }
    return r;
}
