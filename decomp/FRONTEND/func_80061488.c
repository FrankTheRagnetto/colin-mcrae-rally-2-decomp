/* race_save_duel_time_gap - Stores in the settings the time gap needed to win a two-player race played under the time-gap rule. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

typedef struct {
    u8 pad0[0x1C];
    u32 lo : 10;
    u32 field : 4;
    u32 hi : 18;
} Flags;

extern Flags D_8004C64C;

void race_save_duel_time_gap(s32 arg0) {
    D_8004C64C.field = arg0;
}
