/* car_save_damage_for_next_stage - At the end of a stage, copies a player's car damage (knocks, wear, lost parts) into the storage that carries it to the next stage. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s8 b[0x106]; } A;
typedef struct { s8 b[0x29]; } B;
typedef struct { A x; B y; } Dst;
typedef struct { s8 p0[0x106]; A x; s8 p1[0x29]; B y; s8 p2[1]; } Src;
typedef struct { s8 p[0xABA]; s8 who; } C;
extern Src *D_800D6F64;
Dst *car_get_carried_state(s32);
u8 race_get_current_turn(void);
C *car_get(s32);

void car_save_damage_for_next_stage(s32 arg0) {
    C *c = car_get(arg0);
    Src *s = &D_800D6F64[c->who];
    Dst *d = car_get_carried_state(c->who + race_get_current_turn());

    d->x = s->x;
    d->y = s->y;
}
