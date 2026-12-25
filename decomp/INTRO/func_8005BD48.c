/* DecDCTout - Sony library function (LIBPRESS): asks the film-unpacking chip to deliver the unpacked picture into memory. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void DecDCTout(void) {
    sony_mdec_receive_data_intro();
}
