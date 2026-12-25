/* MemCardInit - Sony library function (LIBMCRD): starts the memory card system. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
M2C_UNK _bu_init();                                 /* extern */

void MemCardInit(void) {
    InitCARD();
    StartCARD();
    _bu_init();
}
