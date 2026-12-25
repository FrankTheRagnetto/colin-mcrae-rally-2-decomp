/* race_set_computer_entry - Turns a starting place into a computer driver, storing which driver it is and wiping what the place held before. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u32 a : 6; u32 b : 7; u32 c : 1; u32 d : 4; u32 e : 14; s32 unk4; u8 pad8[0x28]; } StageB;
extern StageB D_8004E050[];

void race_set_computer_entry(u8 arg0, s32 arg1) {

    D_8004E050[arg0].unk4 = 0;
    D_8004E050[arg0].a = 0;
    D_8004E050[arg0].c = 0;
    D_8004E050[arg0].d = arg1;
    D_8004E050[arg0].b = 0;
}
