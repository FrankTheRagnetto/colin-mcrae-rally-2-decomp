/* menu_service_cleanup - Clean-up run when the service area closes: clears one marker, which nothing seen ever reads. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_80077CBD;

void menu_service_cleanup(void) {
    D_80077CBD = 0;
}
