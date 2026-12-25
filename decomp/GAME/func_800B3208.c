/* menu_put_cursor_on_last_line - When the restart or quit question opens after a race, puts the cursor on the last line, the safe choice that does nothing. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
void menu_put_cursor_on_last_line(void *arg0) {
    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, u8 *, 6) - 1);
}
