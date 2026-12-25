/* startIntrVSync - Sony library function (LIBETC). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8004B298;
extern s32 D_8004B2B8;
extern s32 *D_8004B2BC;
extern M2C_UNK func_8003C0C4;
extern M2C_UNK setIntrVSync;

M2C_UNK *startIntrVSync(void) {
    *D_8004B2BC = 0x100;
    D_8004B2B8 = 0;
    func_8003C15C(&D_8004B298, 8);
    InterruptCallback(0, &func_8003C0C4);
    return &setIntrVSync;
}
