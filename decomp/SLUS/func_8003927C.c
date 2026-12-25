/* func_8003927C -  (a best reading, not sure) */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct {
    s32 pad0[2];
    s32 *volatile ptr;
    s32 unkC;
    volatile s32 words;
    volatile s32 left;
    s32 pad18[2];
    volatile s32 pos;
    s32 done;
    s32 pad28;
    volatile s32 cbRead;
    volatile s32 cbData;
    s32 result;
} CdState;
extern CdState D_80049FCC;
extern void (*D_8004A00C)(s32, s32);
extern s32 D_8004A010;
extern void func_80038FD4(void);

void func_8003927C(void) {


    D_80049FCC.ptr += D_80049FCC.words;
    D_80049FCC.left -= 1;
    D_80049FCC.pos += 1;
    if (D_80049FCC.left == 0) {
        CdReadyCallback(D_80049FCC.cbRead);
        if (D_8004A010 & 1) {
            CdDataCallback(D_80049FCC.cbData);
        }
        CdSyncCallback(func_80038FD4);
        CdControlF_v4(9, 0);
        D_80049FCC.done = 1;
        if (D_8004A00C != 0) {
            D_8004A00C(2, D_80049FCC.result);
        }
    }
}
