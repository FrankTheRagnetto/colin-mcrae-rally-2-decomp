/* cd_rewind_pack - Goes back to the first item of the loaded pack file, so its contents can be taken out again from the start. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8005AD7C;
extern s32 D_8005AD80;
extern s32 D_8005AD88;

void cd_rewind_pack(void) {
    D_8005AD88 = 0;
    D_8005AD7C = D_8005AD80;
}
