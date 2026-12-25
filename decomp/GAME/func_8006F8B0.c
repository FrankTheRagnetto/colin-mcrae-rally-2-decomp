/* race_reset_clock - Sets the race clock back to zero at the moment the countdown ends. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 a, b; } S;
extern S D_800DA3DC;
void race_reset_clock(void) { D_800DA3DC.b = 0; D_800DA3DC.a = 0; }
