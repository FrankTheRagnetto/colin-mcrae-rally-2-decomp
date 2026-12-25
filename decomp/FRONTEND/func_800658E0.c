/* race_set_fixed_weather - Switches on or off one fixed weather for the whole rally, instead of a drawn one, and stores which weather it is. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 unk0[0x53C]; s32 unk53C; u8 unk540[0x118]; s8 unk658; } Unk8004FE54;
extern Unk8004FE54 D_8004FE54;

void race_set_fixed_weather(s8 arg0, s32 arg1) {
    D_8004FE54.unk658 = arg0;
    D_8004FE54.unk53C = arg1;
}
