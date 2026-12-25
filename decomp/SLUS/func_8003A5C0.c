/* SpuGetKeyStatus - Sony library function (LIBSPU). */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u16 pad[6]; u16 envx; u16 pad2; } Voice;
extern s32 D_8004A104;
extern  Voice *D_8004B730;

s32 SpuGetKeyStatus(u32 arg0) {
    s32 bit = -1;
    s32 i;
    u16 env;
    s32 m; s32 r;

    for (i = 0; i < 24; i++) {
        if (arg0 & (1 << i)) {
            bit = i;
            break;
        }
    }
    if (bit == -1) return -1;
    env = D_8004B730[bit].envx;
    m = D_8004A104 & (1 << bit);
    do { r = env != 0; } while (0); if (m == 0) { return r << 1; }
    if (env) return 1; return 3;
}
