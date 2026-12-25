/* race_pass_checkpoint_open_lap - Second way of counting checkpoints on a circuit: the start line always restarts the count, and the lap counts as completed only if the last checkpoint was the one just before the line. (a best reading, not sure) */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[6]; s16 cur; u8 pad8[2]; s16 next; u8 padC[8]; s16 n; u8 pad16; s8 unk17; u8 unk18; s8 unk19; u8 pad1A[2]; } Trk;
typedef struct { s32 pad0[3]; s32 count; s32 pad10; s32 t[1]; } Tab;
extern Trk D_800E2480[];
extern Tab D_800E2530;
extern s32 D_800E253C;

void race_pass_checkpoint_open_lap(s32 arg0, s32 arg1) {
    if (D_800E2480[arg0].unk18 != 0) {
        if (D_800E2480[arg0].cur == D_800E253C - 1) {
            D_800E2480[arg0].unk19 = 1;
        }
        D_800E2480[arg0].cur = 0;
        D_800E2480[arg0].next = 1;
        D_800E2480[arg0].n = 0;
        D_800E2480[arg0].unk17 = 1;
    } else if ((arg1 << 16) == D_800E2530.t[D_800E2480[arg0].next]) {
        D_800E2480[arg0].unk17 = 1;
        D_800E2480[arg0].cur = D_800E2480[arg0].next;
        if (++D_800E2480[arg0].next == D_800E2530.count) {
            D_800E2480[arg0].next = 0;
        }
        if (++D_800E2480[arg0].n >= D_800E2530.count) {
            D_800E2480[arg0].n = 0;
        }
    }
}
