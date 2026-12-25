/* menu_set_name_entry_heading - Stores the heading shown above the name entry screens, such as which player is typing. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8009AAA0;

void menu_set_name_entry_heading(s32 arg0) {
    strcpy(&D_8009AAA0, arg0);
}
