/* sony_mdec_timeout_reset - Sony library internals: when the film-unpacking chip stops answering, reports it to a message routine that is empty in this game and resets the chip. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8005AF14;
extern volatile s32 *D_8005D024;
extern volatile s32 *D_8005D030;
extern volatile s32 *D_8005D050;

s32 sony_mdec_timeout_reset(s32 arg0) {
    sys_discard_debug_print(&D_8005AF14, arg0);
    *D_8005D050 = 0x80000000;
    *D_8005D024 = 0;
    *D_8005D030 = 0;
    *D_8005D030;
    *D_8005D050 = 0x60000000;
    return 0;
}
