/* race_set_duel_laps_to_lead - Stores how many laps a driver must lead to win a two-driver race. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

typedef struct {
    u8 pad0[0x674];
    u32 lo : 7;
    u32 field : 4;
    u32 hi : 21;
} Flags;

extern Flags D_8004FE54;

void race_set_duel_laps_to_lead(s32 arg0) {
    D_8004FE54.field = arg0;
}
