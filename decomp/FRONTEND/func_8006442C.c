/* save_detach_all_profiles - Frees all sixteen starting places at once: no profiles attached and no human players. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u32 f; u8 pad[0x2C]; } E;
extern E D_8004E050[];

void save_detach_all_profiles(void) {
    s32 i;

    for (i = 0; i < 0x10; i++) {
        D_8004E050[i].f = (D_8004E050[i].f & ~0x2000) | 0x3C0000;
    }
}
