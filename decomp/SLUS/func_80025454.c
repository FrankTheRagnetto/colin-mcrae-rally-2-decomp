/* gfx_restore_polygon_buffers - Reserves again the two areas for the shapes of each picture, with the same size as before, after a loading job has borrowed the memory. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80049A0C;

void gfx_restore_polygon_buffers(void) {
    gfx_alloc_polygon_buffers(D_80049A0C);
}
