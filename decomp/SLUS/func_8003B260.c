/* SpuQuit - Sony library function (LIBSPU). */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern int D_8004A100;
extern int D_8004A168;
extern volatile int D_8004B768;
extern volatile int D_8004B76C;

void SpuQuit(void) {
    if (D_8004A168 == 1) {
        D_8004A168 = 0;
        EnterCriticalSection();
        D_8004B768 = 0;
        D_8004B76C = 0;
        _SpuDataCallback(0);
        CloseEvent(D_8004A100);
        DisableEvent(D_8004A100);
        ExitCriticalSection();
    }
}
