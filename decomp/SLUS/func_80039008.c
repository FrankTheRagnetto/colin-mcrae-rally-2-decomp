/* func_80039008 -  (a best reading, not sure) */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct {
    s32 pad0[2];
    s32 *volatile ptr;
    s32 unkC;
    volatile s32 words;
    volatile s32 left;
    volatile s32 vsync;
    volatile s32 start;
    volatile s32 pos;
    s32 done;
    s32 pad28;
    volatile s32 cbRead;
    volatile s32 cbData;
    volatile s32 result;
} CdState;
extern CdState D_80049FCC;
typedef struct { s32 *volatile ptr; s32 u4; volatile s32 words; } CdBuf;
extern CdBuf D_80049FD4;
extern volatile s32 D_80049FEC;
extern void (*D_8004A00C)(s32, s32);
extern s32 D_8004A010;
extern s8 D_80048978[];
extern void func_80038FD4(void);
extern void func_8003927C(void);

void func_80039008(u8 arg0, s32 arg1) {
    s32 loc[3]; CdState *p, *r, *w; s32 e; CdBuf *b; volatile s32 *q;

    p = &D_80049FCC; p->result = arg1;
    if (arg0 == 1) {
        if (p->left > 0) {
            if (p->words == 0x200) {
                if (D_8004A010 & 1) {
                    CdDataCallback(0);
                    func_8003F91C(loc, 3);
                    func_8003F93C(0);
                    CdDataCallback(func_8003927C);
                } else {
                    func_8003F95C(loc, 3);
                }
                q = &D_80049FEC; if (CdPosToInt(loc) != *q) { puts(D_80048978); w = (CdState *)((u8 *)q - 0x20); w->left = -1; }
            }
            if (D_8004A010 & 1) {
                func_8003F91C(D_80049FD4.ptr, D_80049FD4.words);
            } else {
                b = &D_80049FD4; func_8003F95C(b->ptr, b->words); r = (CdState *)((u8 *)b - 8); r->ptr = b->ptr + b->words; r->left -= 1; r->pos += 1;
            }
        }
    } else {
        p->left = -1;
    }
     D_80049FCC.vsync = VSync_v3(-1);
    if (D_80049FCC.left < 0) {
        func_8003934C(1);
    }
    if (VSync_v3(-1) > D_80049FCC.start + 0x4B0) {
        D_80049FCC.left = -1;
    }
    if (D_80049FCC.left == 0 || VSync_v3(-1) > D_80049FCC.start + 0x4B0) {
        CdReadyCallback(D_80049FCC.cbRead);
        if (D_8004A010 & 1) {
            CdDataCallback(D_80049FCC.cbData);
        }
        CdSyncCallback(func_80038FD4);
        CdControlF_v4(9, 0);
        D_80049FCC.done = 1;
        if (D_8004A00C != 0) {
            D_8004A00C(D_80049FCC.left == 0 ? 2 : 5, arg1);
        }
    }
}
