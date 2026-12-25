/* pad_decode_raw_data - Translates what a controller sent into buttons and four stick or pedal values, for three kinds: normal pad, pad with sticks, and twist controller or wheel. Pedals pressed by a quarter also count as buttons. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u16 btn; u8 b[4]; } In;
typedef struct { s32 type; s32 btn; s32 pad[5]; s32 a; s32 pad2; s32 b; s32 pad3; s32 c; s32 pad4; s32 d; } Out;
extern s32 D_80049E04;

s32 pad_decode_raw_data(s32 arg0, In *arg1, Out *arg2, s32 arg3) {
    s32 r = 0;

    switch (arg0) {
    case 4:
        if (arg2->type != 0) {
            D_80049E04 |= 1 << arg3;
        }
        arg2->type = 0;
        arg2->btn = (u16)~arg1->btn;
        break;
    case 7:
        if (arg2->type != 2) {
            D_80049E04 |= 1 << arg3;
        }
        arg2->type = 2;
        arg2->btn = (u16)~arg1->btn;
        arg2->a = (arg1->b[2] - 0x80) << 9;
        arg2->b = (arg1->b[3] - 0x80) << 9;
        arg2->c = (arg1->b[0] - 0x80) << 9;
        arg2->d = (arg1->b[1] - 0x80) << 9;
        r = 0x28F5;
        break;
    case 2:
        if (arg2->type != 4) {
            D_80049E04 |= 1 << arg3;
        }
        arg2->type = 4;
        arg2->btn = (u16)~arg1->btn;
        arg2->a = (arg1->b[0] - 0x80) << 9;
        arg2->b = arg1->b[1] << 8;
        arg2->c = arg1->b[2] << 8;
        arg2->d = arg1->b[3] << 8;
        r = 0xCCC;
        if (arg1->b[2] >= 0x40) {
            arg2->btn |= 0x8000;
        }
        if (arg1->b[1] >= 0x40) {
            arg2->btn |= 0x4000;
        }
        if (arg1->b[3] >= 0x40) {
            arg2->btn |= 0x400;
        }
        break;
    default:
        arg2->type = -1;
        arg2->btn = 0;
        break;
    }
    return r;
}
