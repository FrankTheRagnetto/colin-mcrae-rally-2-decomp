/* _card_clear - Sony library function (LIBCARD). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void _card_clear(s32 arg0) {
    _new_card();
    _card_write(arg0, 0x3F, 0);
}
