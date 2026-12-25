/* car_get_tyre_look - Tells how one tyre of a player's car should look: clean, dusty or splashed. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u8 p0[0x90]; s32 v[4]; } S;
S *car_get_tyre_dirt_record(u8);
u8 race_get_current_turn(void);
s32 car_get_tyre_look(s32 arg0, s32 arg1) {
    S *p = car_get_tyre_dirt_record(race_get_current_turn() + arg0);
    if (p != NULL) return p->v[arg1];
    return 0;
}
