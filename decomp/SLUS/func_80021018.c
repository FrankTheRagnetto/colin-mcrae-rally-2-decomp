/* trk_select_knockout_stage - Chooses the track for a knockout duel: the special stage of the rally picked for the tournament. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 pad[0x66C]; u32 a:20; u32 b:5; u32 c:5; u32 d:2; } T;
extern T D_8004FE54;
s32 race_get_knockout_rally(void);

void trk_select_knockout_stage(void) {
    D_8004FE54.b = race_get_knockout_rally();
    D_8004FE54.c = 10;
    race_update_type_flags(&D_8004FE54);
}
