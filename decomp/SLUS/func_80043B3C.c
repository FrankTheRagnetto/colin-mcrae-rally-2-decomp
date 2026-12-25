/* _clr_card_event - Sony library function (LIBMCRD). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
M2C_UNK TestEvent(s32);                             /* extern */
extern s32 D_8005A97C;
extern s32 D_8005A980;
extern s32 D_8005A984;
extern s32 D_8005A988;
extern s32 D_8005A98C;
extern s32 D_8005A990;
extern s32 D_8005A994;
extern s32 D_8005A998;
extern volatile s32 D_8005A99C;
extern volatile s32 D_8005A9A0;
extern volatile s32 D_8005A9A4;
extern volatile s32 D_8005A9A8;
extern volatile s32 D_8005A9AC;
extern volatile s32 D_8005A9B0;
extern volatile s32 D_8005A9B4;
extern volatile s32 D_8005A9B8;

void _clr_card_event(void) {
    TestEvent(D_8005A97C);
    TestEvent(D_8005A980);
    TestEvent(D_8005A984);
    TestEvent(D_8005A988);
    TestEvent(D_8005A98C);
    TestEvent(D_8005A990);
    TestEvent(D_8005A994);
    TestEvent(D_8005A998);
    D_8005A9A8 = 0;
    D_8005A9A4 = D_8005A9A8;
    D_8005A9A0 = D_8005A9A4;
    D_8005A99C = D_8005A9A0;
    D_8005A9B8 = 0;
    D_8005A9B4 = D_8005A9B8;
    D_8005A9B0 = D_8005A9B4;
    D_8005A9AC = D_8005A9B0;
}
