/* _padChkRC2wait - Sony library function (LIBPAD). */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define RCNT2 (*(volatile u16 *)0x1F801120)
#define RCNT2_MODE (*(volatile u16 *)0x1F801124)
#define RCNT2_TARGET (*(volatile u16 *)0x1F801128)
extern s32 D_80059478;
extern s32 D_8005947C;

s32 _padChkRC2wait(void) {
    s32 n = RCNT2;


    if (n < D_80059478) {
        if (RCNT2_TARGET != 0) {
            n += RCNT2_TARGET;
        } else {
            n += 0x10000;
        }
    }
    if (RCNT2_MODE & 0x200) {
        return n - D_80059478 >= D_8005947C;
    }
    return (n - D_80059478) >> 3 >= D_8005947C;
}
