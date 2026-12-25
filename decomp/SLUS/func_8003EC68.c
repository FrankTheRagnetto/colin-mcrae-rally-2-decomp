/* save_check_card - Checks whether a memory card is in the slot and ready, accepts a freshly inserted one, and remembers whether it is formatted. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_80048B00[];
extern u8 D_8004B3C4[];
extern u8 D_80054B6C[];

s32 save_check_card(s32 arg0) {
    s32 r;
    s32 chan = ((arg0 & 1) << 4) | (arg0 >> 1);

    r = 0;
    MemCardSync(0, 0, NULL);
    MemCardExist(chan);
    MemCardSync(0, 0, &r);
    if (r == 0 && D_8004B3C4[arg0] == 0) {
        r = 4;
    }
    sprintf(D_80054B6C, D_80048B00, arg0);
    if (r == 3) {
        MemCardAccept(chan);
        MemCardSync(0, 0, &r);
        if (r == 4) {
            D_8004B3C4[arg0] = 0;
        } else {
            D_8004B3C4[arg0] = 1;
        }
        if (r != 4) {
            MemCardExist(chan);
            MemCardSync(0, 0, &r);
        }
        sprintf(D_80054B6C, D_80048B00, arg0);
    }
    return r;
}
