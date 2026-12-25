/* ai_get_ghost_player - Tells which player's car and setup the ghost should use, or none, in which case the ghost keeps the car it was given. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800DE3A8;

s8 ai_get_ghost_player(void) {
    return D_800DE3A8;
}
