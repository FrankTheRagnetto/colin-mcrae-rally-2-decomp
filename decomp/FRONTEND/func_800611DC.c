/* cam_get_default_view - Tells the camera view given to a new driver at the start: the last favourite view stored in the general settings. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8004C684;

s32 cam_get_default_view(void) {
    return D_8004C684;
}
