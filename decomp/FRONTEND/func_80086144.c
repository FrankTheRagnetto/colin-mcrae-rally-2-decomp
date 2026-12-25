/* save_continue_saved_championship - Loads a saved championship from the memory card and, if that worked, leaves the menus to carry on with it. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void save_continue_saved_championship(void) {
    if (save_load_championship() & 0xFF) {
        menu_request_exit(0, 1, 0);
    }
}
