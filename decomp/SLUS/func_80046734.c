/* menu_init_page - Starts an empty menu page: its title, the page to go back to, the line the cursor starts on, whether the cursor wraps round, and whether lines run down or across the screen. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct {
    s32 f0; s16 f4; s8 f6, f7; s32 f8;
    s8 a; s8 b; u32 b16 : 1; u32 b17 : 1; u32 b18 : 1; u32 b19 : 1; u32 b20 : 1; u32 b21 : 1; u32 b22 : 1; u32 b23 : 2; u32 b25 : 7;
    u8 pad[0x1A4];
    s32 f1B4, f1B8, f1BC, f1C0, f1C4;
} Obj;

void menu_init_page(Obj *o, s32 arg1, s16 arg2, s32 arg3, s32 arg4, s32 arg5, u8 arg6, s32 arg7, s32 arg8) {
    o->f0 = arg1;
    o->f4 = arg2;
    if (arg4 != -1) {
        o->f8 = arg4;
    } else {
        o->f8 = 0;
    }
    o->a = -1;
    o->f6 = 0;
    o->f7 = 0;
    o->b20 = arg6;
    o->b = arg8;
    o->b16 = 1;
    o->b17 = 1;
    o->b18 = 1;
    o->b19 = 1;
    o->f7 = arg7;
    o->f1B4 = 0;
    o->f1B8 = 0;
    o->f1BC = 0;
    o->f1C0 = 0;
    o->f1C4 = arg5;
    o->b21 = 1;
    o->b22 = arg4 == -1;
    o->b25 = 0;
}
