/* race_set_ghost_enabled - Switches the ghost car on or off in the settings when the options page is confirmed. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 pad[0x18]; u32 a:30; u32 b:1; u32 c:1; } T;
extern T D_8004C64C;
void race_set_ghost_enabled(s32 arg0) { D_8004C64C.b = arg0; }
