/* trk_clear_visible_squares - Wipes the marks that say which map squares can be seen, before they are worked out again for a view. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800583D0;

void trk_clear_visible_squares(void) {
    sys_fill_memory(&D_800583D0, 0, 0x100);
}
