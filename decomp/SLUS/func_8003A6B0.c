/* SpuSetTransferMode - Sony library function (LIBSPU). */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
extern s32 D_8004A108;
extern s32 D_8004B74C;
void SpuSetTransferMode(s32 a) { s32 v; switch (a) { case 0: v = 0; break; case 1: v = 1; break; default: v = 0; } D_8004A108 = a; D_8004B74C = v; }
