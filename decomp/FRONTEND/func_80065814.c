/* race_set_knockout_rounds - Stores how many rounds the knockout tournament has, from one (just a final) to four (starting with eight duels). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 pad[0x678]; u32 low : 3; u32 rest : 29; } S;
extern S D_8004FE54;

void race_set_knockout_rounds(s32 arg0) {
    D_8004FE54.low = arg0;
}
