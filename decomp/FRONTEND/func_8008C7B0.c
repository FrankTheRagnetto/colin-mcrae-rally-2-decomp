/* menu_get_duel_rules_page - Hands over the page where two players set the rules of their arcade race: how it is won, a number from 1 to 10, and an on/off choice. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800A3BA8;

M2C_UNK *menu_get_duel_rules_page(void) {
    return &D_800A3BA8;
}
