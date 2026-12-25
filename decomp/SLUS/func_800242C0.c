/* race_get_rally_time_at_place - Gives the total rally time, in hundredths of a second, of whoever holds a given place. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s8 idx[0x20]; s32 v[8]; } S;
extern S D_800506C0;
void race_get_rally_time_at_place(s32 arg0) { race_time_to_hundredths(D_800506C0.v[D_800506C0.idx[arg0]]); }
