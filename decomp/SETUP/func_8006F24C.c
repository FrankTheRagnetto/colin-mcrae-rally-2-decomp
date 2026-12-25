/* save_store_rally_from_service - Starts saving the rally in progress when the save choice of the service area is carried out. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void save_store_rally_from_service(void) {
    save_write_championship();
}
