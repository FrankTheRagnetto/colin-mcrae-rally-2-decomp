/* race_set_duel_rules_on - Switches the special two-driver winning rules on or off. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 pad[0x674]; u32 lo : 11; u32 bit : 1; u32 hi : 20; } S;
extern S D_8004FE54;

void race_set_duel_rules_on(u8 arg0) {
    if (arg0) {
        D_8004FE54.bit = 1;
    } else {
        D_8004FE54.bit = 0;
    }
}
