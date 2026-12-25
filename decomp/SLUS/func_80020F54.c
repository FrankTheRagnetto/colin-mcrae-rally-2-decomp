/* race_get_knockout_rounds - Tells how many rounds the knockout tournament has, from one (only a final) to four (starting with eight duels). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800504CC;

s32 race_get_knockout_rounds(void) {
    return D_800504CC & 7;
}
