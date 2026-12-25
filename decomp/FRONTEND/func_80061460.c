/* race_set_catch_up_help - Switches on or off the help that gives the car behind more power in two-player arcade races. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 unk0[7]; u32 unk1C_0 : 9; u32 unk1C_9 : 1; u32 unk1C_10 : 22; } Unk8004C64C;
extern Unk8004C64C D_8004C64C;

void race_set_catch_up_help(s32 arg0) {
    D_8004C64C.unk1C_9 = arg0;
}
