/* hud_set_default_clock_shown - Copies into the general settings whether the clock panel is shown during the race; nothing seems to read this copy. (a best reading, not sure) */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 pad[0x18]; u32 a:27; u32 b:1; u32 c:4; } T;
extern T D_8004C64C;
void hud_set_default_clock_shown(s32 arg0) { D_8004C64C.b = arg0; }
