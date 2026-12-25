/* menu_remember_screen_position - Remembers where the picture sits on the television before the player starts moving it, so the old position can be brought back. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern void *D_80049A00;
extern u8 D_80098840;
extern u8 D_80098841;

void menu_remember_screen_position(void) {
    D_80098840 = M2C_FIELD(D_80049A00, u8 *, 0x4158);
    D_80098841 = M2C_FIELD(D_80049A00, u8 *, 0x4159);
}
