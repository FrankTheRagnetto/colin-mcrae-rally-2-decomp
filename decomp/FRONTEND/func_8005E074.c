/* save_update_profile_file - Writes a player's profile over the copy already on the memory card; if that file is not there it does not make a new one but says so. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80090AAC;
extern s32 D_80090AB0;
extern s32 D_80090AB4;
extern s32 D_80090ABC;
extern s32 D_80090AC0;
extern s32 D_80090AC4;
extern s32 D_80090AC8;
extern s32 D_80090ACC;
extern u8 D_80090AD0;
extern u8 D_80090AD1;
extern s32 D_80090AD4;
extern s32 D_80090AE4;
extern s32 D_80090AE8;
extern u8 D_80090AF8[];
extern u8 *D_8009A570;
void sprintf(u8 *, u8 *, ...);
u8 *text_get_string(s32);
s32 save_write_card_data(s32, s32, s32, u16, u16, s32, s32);
s32 save_check_file_exists(s32, s32);

static __inline__ void msg(u8 *text, s32 kind, s32 secs) {
    D_80090AD4 = kind;
    D_80090AE4 = secs;
    D_80090AE8 = 0;
    D_8009A570 = D_80090AF8;
    sprintf(D_80090AF8, text, D_80090AB4 + 1, D_80090AB4 + 1);
    if (D_80090AE4 > 0) {
        D_80090AE4 *= 60;
    }
    D_80090AAC = 1;
    D_80090AB0 = 1;
}

void save_update_profile_file(void) {
    s32 r;

    r = save_check_file_exists(D_80090ABC, D_80090AB4);
    if (r == 1) {
        if (D_80090AD1) {
            msg(text_get_string(0xF9), 0x14, -1);
        } else {
            msg(text_get_string(0xFA), 0x14, -1);
        }
    } else if (r == 5) {
        msg(text_get_string(0x10C), 0x14, -1);
    } else if (r == 4) {
        msg(text_get_string(0x10C), 0x14, -1);
    } else {
        if (r == 0) {
            r = save_write_card_data(D_80090ABC, D_80090AB4, D_80090AC4, D_80090AC8, D_80090ACC, D_80090AC0, 0);
        }
        if (r >= 8) goto other;
        if (r >= 2) goto other;
        switch (r) {
        case 0:
            D_80090AD0 = 1;
            msg(text_get_string(0x10D), 4, 2);
            break;
        case 1:
            msg(text_get_string(D_80090AD1 ? 0xF9 : 0xFA), 0x1C, -1);
            break;
        default:
        other:
            msg(text_get_string(0x10E), 0x1C, -1);
        }
    }
}
