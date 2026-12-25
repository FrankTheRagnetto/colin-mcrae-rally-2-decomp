/* menu_set_speed_in_mph - Stores the player's choice of speed unit in the settings: miles per hour or kilometres per hour. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 pad[0x18]; u32 a:31; u32 b:1; } T;
extern T D_8004C64C;
void menu_set_speed_in_mph(s32 arg0) { D_8004C64C.b = arg0; }
