/* snd_get_duel_sample_base - Tells the number of the first beep sample used in two-driver races, for the closing time gap and the lap-lead warnings. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
s32 snd_get_duel_sample_base(void) {
    return 0x100;
}
