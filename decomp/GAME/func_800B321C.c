/* menu_go_from_table_to_next_page - When the player confirms on a scrolling results table, plays the menu sound and opens the page that follows it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_go_from_table_to_next_page(void *arg0) {
    menu_request_page(M2C_FIELD(arg0, s32 *, 0x1C));
}
