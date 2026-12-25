/* save_clear_unlocks_changed - Clears the note saying that something new was unlocked, once the settings have been offered for saving. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_8004925D;

void save_clear_unlocks_changed(void) {
    D_8004925D = 0;
}
