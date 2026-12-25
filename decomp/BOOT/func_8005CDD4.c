/* sony_mdec_get_status - Sony library internals: reads the film-unpacking chip's status; no caller was found. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 *D_8005D050;

s32 sony_mdec_get_status(void) {
    return *D_8005D050;
}
