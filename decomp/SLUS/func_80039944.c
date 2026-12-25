/* CdSync - Sony library function: checks, or waits for, the end of the last order given to the disc drive. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
M2C_UNK CD_sync_v4();                               /* extern */

void CdSync(void) {
    CD_sync_v4();
}
