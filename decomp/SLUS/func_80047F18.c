/* menu_stop_slide - Marks one slide or fade as finished, which frees its slot for another. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 unk0; u8 pad1[0x2B]; } Unk8004C4C4;
extern Unk8004C4C4 D_8004C4C4[];

void menu_stop_slide(u8 *arg0) {
    D_8004C4C4[*arg0].unk0 = 5;
}
