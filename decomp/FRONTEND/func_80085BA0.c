/* menu_update_rally_records_page - Keeps the strip of rally names sliding on the page of best whole-rally times. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8009B248;

void menu_update_rally_records_page(void) {
    menu_slide_title(&D_8009B248);
}
