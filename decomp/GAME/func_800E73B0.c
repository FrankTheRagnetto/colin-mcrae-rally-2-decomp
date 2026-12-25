/* ai_init_network_bias - Sets the constant input, always 1, in each of the four layers of the rivals' neural network. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 a; u8 pad[0x2C]; } E;
extern E D_800E71F0[];

void ai_init_network_bias(void) {
    s32 one = 0x10000;
    s32 i;

    for (i = 3; i >= 0; i--) {
        D_800E71F0[i].a = one;
    }
}
