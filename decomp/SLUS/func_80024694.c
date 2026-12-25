/* menu_get_state_machine - Hands over the record that says which main menu stage is running, so a menu can ask to move to another one. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80050788;

M2C_UNK *menu_get_state_machine(void) {
    return &D_80050788;
}
