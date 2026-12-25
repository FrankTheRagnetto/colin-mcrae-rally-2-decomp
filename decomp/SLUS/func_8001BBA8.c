/* gfx_get_part_draw_order - Reads the drawing order of one piece of a 3D model; zero if the piece has no model. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u8 p0[0x4A]; s16 x4A; } B;
typedef struct { u8 p0[0x10]; B *b; u8 p14[0xA0]; u8 off; } A;

s32 gfx_get_part_draw_order(A *arg0) {
    s32 ret = 0;
    if (arg0 != NULL && arg0->off == 0) {
        B *b = arg0->b;
        if (b != NULL) ret = b->x4A;
    }
    return ret;
}
