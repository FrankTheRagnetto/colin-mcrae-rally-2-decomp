/* race_set_saved_rival_count - Remembers how many rival cars, from one to five, were chosen for a single-player arcade race. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 pad[0x1C]; u32 b0 : 6; u32 b6 : 3; u32 b9 : 23; } S;
extern S D_8004C64C;

void race_set_saved_rival_count(s32 arg0) {
    D_8004C64C.b6 = arg0;
}
