/* MemCardFormat - Sony library function (LIBMCRD). */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
extern u8 D_80048F8C[]; extern s32 D_8005A8CC;
s32 MemCardFormat(void) { volatile s32 *p = &D_8005A8CC; s32 r; if (*p) { sys_discard_debug_print(D_80048F8C); return -1; } r = _card_format2(); if (r != 0) { if (r != 4) return func_800433C4(r); return 2; } return 0; }
