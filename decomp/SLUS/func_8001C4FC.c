/* text_free_fonts - Throws away all the loaded letter styles and gives their memory back. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 unk0; s32 unk4; u8 pad[8]; s32 unk10; s32 unk14; } E;
extern E *D_80049240;
extern u32 D_80049244;

s32 text_free_fonts(void) {
    u8 i;

    for (i = 0; i < D_80049244; i++) {
        sys_free_memory(D_80049240[i].unk10);
        D_80049240[i].unk4 = 0;
    }
    sys_free_memory(D_80049240);
    D_80049240 = 0;
    D_80049244 = 0;
    return 1;
}
