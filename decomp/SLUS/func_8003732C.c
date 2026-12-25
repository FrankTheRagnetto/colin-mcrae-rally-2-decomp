/* _padRecvAtLoadInfo - Sony library function (LIBPAD). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct {
    u8 pad0[0x3C];
    u8 *volatile rx;
    u8 pad40[6];
    u8 state, cnt, f48, f49;
    u8 pad4A[0x19];
    u8 f63[0x80];
    u8 fE3, fE4, fE5;
    u16 fE6;
    u8 fE8, fE9, fEA, fEB;
    u16 fEC, fEE;
} Pad;
extern void (*D_80049F18)(Pad *);
s32 _padGetActSize(Pad *);

s32 _padRecvAtLoadInfo(Pad *p) {
    u16 n;
    u8 *rx, *rx3, *rx4;

    switch (p->state) {
    case 2:
        rx = p->rx;
        if (rx[7] != 0) {
            return 0;
        }
        if (p->fE3 == rx[3] && p->fE4 == rx[4] && p->fE9 == rx[5] && p->fEA == rx[6]) {
            p->fEE = 0;
        } else {
            p->fEE = 0xFFFF;
        }
        p->fE3 = p->rx[3];
        p->fE4 = p->rx[4];
        p->fE6 = 0;
        p->fE9 = p->rx[5];
        p->fEA = p->rx[6];
        p->fEC = 0;
        if (p->fEE != 0) {
            return 0;
        }
        p->fEB = 0;
        break;
    case 3:
        rx3 = p->rx;
        if (rx3[2] != 0 || rx3[3] != 0) {
            return 0;
        }
        p->fE6 = rx3[5] + (rx3[4] << 8);
        if (p->fEE != p->fE6) {
            p->fEE = p->fE6;
            return 0;
        }
        p->fEE = 0xFFFF;
        p->fEB = 0;
        p->cnt = 0;
        break;
    case 4:
        rx4 = p->rx;
        if (rx4[2] != 0 || rx4[3] != 0) {
            return 0;
        }
        n = p->fEC + 8;
        p->fEC = n + ((rx4[4] + 3) & 0x1FC);
        if (++p->cnt < p->fEA) {
            return 0;
        }
        if (_padGetActSize(p) > 0x80) {
            D_80049F18(p);
            p->state = 0xFE;
            p->f49 = 2;
        } else {
            if (p->fEE != p->fEC) {
                p->fEE = p->fEC;
                p->cnt = 0;
                p->fEC = 0;
                return 0;
            }
            p->fEE = 0;
            p->fEB = 0;
            p->state = 0xFF;
            _padLoadActInfo(p, p->f63);
            p->state = 2;
        }
        return 0;
    }
    return 1;
}
