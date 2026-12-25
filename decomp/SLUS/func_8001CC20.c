/* snd_set_codriver_volume - Saves the co-driver's voice volume chosen by the player, from 0 to 100. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 pad[0x18]; u32 a:14; u32 b:7; u32 c:11; } T;
extern T D_8004C64C;
void snd_set_codriver_volume(s32 arg0) { D_8004C64C.b = arg0; }
