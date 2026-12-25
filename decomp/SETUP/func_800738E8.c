/* menu_free_stage_maps - Gives back the memory used by the stage map file when the service area closes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8007C918;

s32 menu_free_stage_maps(void) {
    if (D_8007C918 != 0) {
        sys_free_memory(D_8007C918);
    }
    return 1;
}
