/* text_set_unused_value - Stores a number that nothing in the game ever reads back; it looks like a leftover from the text code. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8004C644;

void text_set_unused_value(s32 arg0) {
    D_8004C644 = arg0;
}
