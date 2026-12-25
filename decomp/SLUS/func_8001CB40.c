/* gfx_set_split_stacked - Saves whether the two-player split screen puts the views one above the other or side by side. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 pad[0x14]; u32 a:18; u32 b:1; u32 c:13; } T;
extern T D_8004C64C;
void gfx_set_split_stacked(s32 arg0) { D_8004C64C.b = arg0; }
