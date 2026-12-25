/* ai_load_driving_file - Asks for the rivals' driving file to be set up while the race is loading, and passes back where the free memory after it begins. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void ai_load_driving_file(void) {
    ai_unpack_driving_file();
}
