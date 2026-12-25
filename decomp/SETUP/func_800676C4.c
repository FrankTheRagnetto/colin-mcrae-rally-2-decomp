/* text_free_service_texts - Throws away the service area texts and their line list when the service area closes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80075D90;

s32 text_free_service_texts(void) {
    if (&D_80075D90 != NULL) {
        sys_free_memory(D_80075D90);
        D_80075D90 = 0;
    }
    text_free_line_table();
    return 1;
}
