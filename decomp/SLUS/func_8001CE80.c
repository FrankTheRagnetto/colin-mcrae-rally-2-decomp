/* race_is_cheat_on - Says whether one of the eight bonus cheats is working in this race, for example low gravity or monster truck. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
extern u8 D_8004C66E;
s32 race_is_cheat_on(s32 arg0) { s32 m = 1 << arg0; return (D_8004C66E & m) != 0; }
