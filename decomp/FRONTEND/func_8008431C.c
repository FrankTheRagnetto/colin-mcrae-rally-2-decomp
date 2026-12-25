/* save_close_driver_load_page - When the page for loading a saved driver closes, goes back to the first memory card slot and turns the menu sound on again. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void save_close_driver_load_page(void) {
    menu_set_active_pad(0);
    menu_set_sounds_enabled(1);
}
