/* text_init_fonts - Makes room for a given number of letter styles, all empty at first, and arranges for them to be cleared away later. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
extern s32 D_80049240;
extern s32 D_80049244;
extern s32 D_8004C644;
extern void text_free_fonts(void);

s32 text_init_fonts(u8 arg0) {
    s32 r, q;
    D_8004C644 = 0;
    { s32 *p = &D_80049240; *p = sys_alloc_memory(arg0 * 0x18);
    if (*p != 0) {
        sys_fill_memory(*p, 0, arg0 * 0x18);
        D_80049244 = arg0;
        return sys_register_cleanup(text_free_fonts, 0);
}}
    return -1;
}

