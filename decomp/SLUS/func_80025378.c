/* gfx_set_polygon_buffer_size - Reserves the two areas for the shapes of each picture with a new size, chosen by whoever calls. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void gfx_set_polygon_buffer_size(void) {
    gfx_alloc_polygon_buffers();
}
