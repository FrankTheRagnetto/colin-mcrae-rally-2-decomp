/* race_set_duel_time_gap - Stores the lead, in seconds, a driver must open to win a two-driver race. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 unk0[0x674]; u32 unk674_0 : 3; u32 unk674_3 : 4; u32 unk674_7 : 25; } Unk8004FE54;
extern Unk8004FE54 D_8004FE54;

void race_set_duel_time_gap(s32 arg0) {
    D_8004FE54.unk674_3 = arg0;
}
