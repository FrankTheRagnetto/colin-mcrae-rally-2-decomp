/* text_load_boot_text - Prepares the start-up program's text in the current language and arranges for it to be thrown away when start-up ends. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 v[5]; } T;
extern T D_8005AE68;
extern s32 D_8005CE78;
extern s32 D_80073F68[];
s32 text_free_boot_text(void);

s32 text_load_boot_text(void) {
    T t = D_8005AE68;
    u8 i = text_get_language();
    D_8005CE78 = D_80073F68[i];
    if (D_8005CE78 != 0) {
    text_build_line_table(1, 1, &D_8005CE78);
    sys_register_cleanup(text_free_boot_text, 0);
    return 1;
    }
    return 0;
}
