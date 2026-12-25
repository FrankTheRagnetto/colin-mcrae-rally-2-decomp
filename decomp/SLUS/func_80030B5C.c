/* pad_get_connected_mask - Checks which of the eight possible controllers are plugged in and returns them as one bit each. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 id; u8 pad[0x68]; } E;
extern s32 D_80049E08;
extern E D_80057EC4[];

s32 pad_get_connected_mask(void) {
    s32 m = 0;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (D_80057EC4[i].id != -1) {
            m |= 1 << i;
        }
    }
    D_80049E08 = m;
    return m;
}
