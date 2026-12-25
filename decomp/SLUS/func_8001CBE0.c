/* snd_set_effects_volume - Saves the sound effects volume chosen by the player, from 0 to 100. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

typedef struct {
    u8 pad0[0x18];
    u32 lo : 7;
    u32 field : 7;
    u32 hi : 18;
} Flags;

extern Flags D_8004C64C;

void snd_set_effects_volume(s32 arg0) {
    D_8004C64C.field = arg0;
}
