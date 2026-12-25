/* race_check_car_finished - Marks a car as finished once it has reached the target lap and timing point, except in duels won by a time gap, which have no fixed end. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 p0[4]; s16 x, y; u8 p1[4]; s16 x2, y2; u8 p2[10]; s8 f; u8 p3; } E;
extern E D_800E2480[];

void race_check_car_finished(s32 arg0) {
    E *b = D_800E2480;
    E *e = (E *)((arg0 * 0x1C) + (u32)b);

    if (e->x == e->x2 && e->y == e->y2) {
        e->f = 1;
        if ((race_is_duel_rule_on() & 0xFF) && (race_get_duel_rule() == 1)) {
            e->f = 0;
        }
    }
}
