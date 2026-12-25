/* save_list_card_files - Lists the names of the files on a memory card, up to fifteen. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 b[0x28]; } Dir;
typedef struct { u8 b[0x16]; } Ent;
typedef struct { s16 n; Ent e[15]; } List;
extern u8 D_80048AFC[];
extern Dir D_8005A3E4[];

s32 save_list_card_files(s32 arg0, List *arg1) {
    s32 n;
    s32 r;
    s32 i;
    s32 chan = ((arg0 & 1) << 4) | (arg0 >> 1);

    MemCardSync(0, 0, 0);
    r = MemCardGetDirentry(chan, D_80048AFC, D_8005A3E4, &n, 0, 0xF);
    if (arg1 != NULL) {
        if (r == 0) {
            arg1->n = n;
            for (i = 0; i < n; i++) {
                strcpy(&arg1->e[i], &D_8005A3E4[i]);
            }
        } else {
            arg1->n = 0;
        }
    }
    return r;
}
