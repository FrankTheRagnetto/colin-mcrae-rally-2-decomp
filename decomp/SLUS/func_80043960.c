/* _card_start - Sony library function (LIBMCRD). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
M2C_UNK EnableEvent(s32);                           /* extern */
s32 EnterCriticalSection();                         /* extern */
M2C_UNK ExitCriticalSection();                      /* extern */
s32 OpenEvent(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
extern s32 D_8005A97C;
extern s32 D_8005A980;
extern s32 D_8005A984;
extern s32 D_8005A988;
extern s32 D_8005A98C;
extern s32 D_8005A990;
extern s32 D_8005A994;
extern s32 D_8005A998;
extern M2C_UNK func_800438C0;
extern M2C_UNK func_800438D4;
extern M2C_UNK func_800438E8;
extern M2C_UNK func_800438FC;
extern M2C_UNK func_80043910;
extern M2C_UNK func_80043924;
extern M2C_UNK func_80043938;
extern M2C_UNK func_8004394C;

void _card_start(void) {
    s32 temp_s0;

    temp_s0 = EnterCriticalSection();
    D_8005A97C = OpenEvent(0xF4000001, 4, 0x1000, &func_800438C0);
    D_8005A980 = OpenEvent(0xF4000001, 0x8000, 0x1000, &func_800438D4);
    D_8005A984 = OpenEvent(0xF4000001, 0x100, 0x1000, &func_800438E8);
    D_8005A988 = OpenEvent(0xF4000001, 0x2000, 0x1000, &func_800438FC);
    D_8005A98C = OpenEvent(0xF0000011, 4, 0x1000, &func_80043910);
    D_8005A990 = OpenEvent(0xF0000011, 0x8000, 0x1000, &func_80043924);
    D_8005A994 = OpenEvent(0xF0000011, 0x100, 0x1000, &func_80043938);
    D_8005A998 = OpenEvent(0xF0000011, 0x2000, 0x1000, &func_8004394C);
    EnableEvent(D_8005A97C);
    EnableEvent(D_8005A980);
    EnableEvent(D_8005A984);
    EnableEvent(D_8005A988);
    EnableEvent(D_8005A98C);
    EnableEvent(D_8005A990);
    EnableEvent(D_8005A994);
    EnableEvent(D_8005A998);
    _clr_card_event();
    if (temp_s0 == 1) {
        ExitCriticalSection();
    }
}
