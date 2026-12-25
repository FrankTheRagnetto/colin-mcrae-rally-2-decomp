/* sys_skip_next_drawing - Asks to leave out the drawing part of the current turn once, used after the screen layout has changed or a message screen has just closed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_80049ED0;

void sys_skip_next_drawing(void) {
    D_80049ED0 = 1;
}
