/* sony_mdec_timeout_reset_intro - When the video unpacking chip stops answering, reports it (the report is switched off in this version) and resets the chip. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern M2C_UNK D_8005AE84;
extern volatile s32 *D_8005C2F0;
extern volatile s32 *D_8005C2FC;
extern volatile s32 *D_8005C31C;

s32 sony_mdec_timeout_reset_intro(s32 arg0) {
    sys_discard_debug_print(&D_8005AE84, arg0);
    *D_8005C31C = 0x80000000;
    *D_8005C2F0 = 0;
    *D_8005C2FC = 0;
    *D_8005C2FC;
    *D_8005C31C = 0x60000000;
    return 0;
}
