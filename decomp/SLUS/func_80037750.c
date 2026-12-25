/* func_80037750 -  (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u8 n; u8 p1[3]; u8 *p; } Act;
typedef struct { u16 *f0; u8 (*f4)[5]; Act *f8; u8 pC[0x30]; u8 *buf; u8 p40[6]; u8 state, idx, cnt, f49; u8 p4A[0x99]; u8 fE3; u8 pE4[5]; u8 fE9, fEA, fEB; u8 pEC[2]; u16 fEE; } Pad;
extern u8 *D_80059474;
static inline s32 hi(s32 x) { return x >> 7; }
s32 func_80037750(Pad *arg0) {
    s32 n;
    u8 *src, *q;
    Act *act;
    u16 v;
    switch (arg0->state) {
    case 2:
        if (arg0->buf[2] == 0 && arg0->buf[3] == 0) {
            arg0->f0[arg0->idx] = arg0->buf[5] + (arg0->buf[4] << 8);
            if (arg0->fEE != arg0->f0[arg0->idx]) {
                arg0->fEE = arg0->f0[arg0->idx];
                return 0;
            }
            arg0->fEE = 0;
            arg0->fEB = 0;
            if (++arg0->idx >= arg0->fE3) {
                arg0->idx = 0;
                return 1;
            }
        }
        return 0;
    case 3:
        if (arg0->buf[2] == 0 && arg0->buf[3] == 0) {
            q = arg0->f4[arg0->idx];
            if (q[0] == arg0->buf[4] && q[1] == (arg0->buf[5] & 0x7F) && q[2] == arg0->buf[6] && q[3] == arg0->buf[7] && q[4] == hi(arg0->buf[5])) arg0->fEE = 0;
            else arg0->fEE = 0xFFFF;
            q[0] = arg0->buf[4];
            q[1] = arg0->buf[5] & 0x7F;
            q[2] = arg0->buf[6];
            q[3] = arg0->buf[7];
            q[4] = hi(arg0->buf[5]);
            if (arg0->fEE == 0) {
                arg0->fEB = 0;
                if (++arg0->idx >= arg0->fE9) {
                    arg0->idx = 0;
                    arg0->cnt = 0;
                    break;
                }
            }
        }
        return 0;
    case 4:
        if (arg0->buf[2] != 0) {
            arg0->cnt = 0;
            return 0;
        }
        act = &arg0->f8[arg0->idx];
        if (arg0->cnt == 0) {
            n = 3;
            act->n = arg0->cnt = arg0->buf[4];
            src = arg0->buf + 5;
            if (arg0->idx == 0) D_80059474 = act->p = (u8 *)arg0->f8 + arg0->fEA * 8;
            else D_80059474 = act->p = act[-1].p + ((act[-1].n + 3) & 0x1FC);
        } else {
            n = 5;
            src = arg0->buf + 3;
        }
        if (--n != -1) { if (arg0->idx) q = 0; do {
            if (arg0->cnt == 0) goto out;
            if (D_80059474 >= &arg0->fE3) {
                arg0->idx = 0;
                arg0->cnt = 0;
                return 0;
            }
            if (*D_80059474 != *src) arg0->fEE = 0xFFFF;
            *D_80059474++ = *src++;
            arg0->cnt--;
        } while (--n != -1); }
    out:
        if (arg0->cnt == 0) {
            if (arg0->fEE != 0) {
                arg0->fEE = 0;
                arg0->cnt = 0;
                return 0;
            }
            if (++arg0->idx >= arg0->fEA) {
                arg0->f49 = 6;
                arg0->state = 0xFE;
                arg0->fEB = 0;
                return 0;
            }
            arg0->cnt = 0;
            arg0->fEB = 0;
            return 0;
        }
        return 0;
    }
    return 1;
}
