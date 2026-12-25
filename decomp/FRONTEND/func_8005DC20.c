/* save_write_file - Writes a file to the memory card, first asking before replacing an existing one, and offers to format the card if needed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_80054B6C[];
extern u8 D_8005AEAC[];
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
extern s32 D_80090AD8;
extern s32 D_80090AE0;
extern s32 D_80090AE4;
extern s32 D_80090AE8;
extern s32 D_80090AEC;
extern s32 D_80090AF0;
extern u8 D_80090AF4;
extern s8 D_80090AF5;
extern u8 D_80090AF8[];
extern u8 *D_8009A570;
extern u8 *D_8009A574;
extern u8 *D_8009A57C;
u8 *text_get_string(s32);
s32 save_write_card_data(s32, s32, s32, u16, u16, s32, s32);
s32 save_check_file_exists(s32, s32);

static inline void state(s32 n) { D_80090AB0 = D_80090AAC = n; }
static inline void msg(u8 *txt, s32 icon, s32 time) {
    D_80090AD4 = icon; D_80090AE4 = time; D_80090AE8 = 0; D_8009A570 = D_80090AF8;
    sprintf(D_80090AF8, txt, D_80090AB4 + 1, D_80090AB4 + 1);
    if (D_80090AE4 > 0) { D_80090AE4 *= 60; }
}
static inline void ask(u8 *yes, u8 *no, u8 *txt, s32 icon, s32 b, s32 on) {
    D_80090AD8 = icon; D_80090AE0 = b; D_80090AEC = on; D_80090AF0 = 2; D_80090AF5 = 1;
    D_8009A574 = yes; D_8009A57C = no;
    sprintf(D_80090AF8, txt, D_80090AB4 + 1, D_80090AB4 + 1);
    D_8009A570 = D_80090AF8;
}
#define ASK(t, i, y, n) ask(y, n, t, i, 0x12, 1)
#define R1 r
#define YN
#define Y text_get_string(5)
#define N text_get_string(4)
void save_write_file(void) {
    s32 r; u8 *txt;
    r = save_check_file_exists(D_80090ABC, D_80090AB4);
    if (r == 0 && D_80090AF4 == 0) {
        D_80090AF4 = 1; YN
        ASK(text_get_string(0xF7), 0xC, Y, N);
        state(2);
    } else {
        if (r == 0 || r == 5) r = save_write_card_data(D_80090ABC, D_80090AB4, D_80090AC4, D_80090AC8, D_80090ACC, D_80090AC0, 0);
        switch (r) {
        case 0: D_80090AD0 = 1; msg(text_get_string(0xF8), 4, 2); state(1); break;
        case 1:
            if (D_80090AD1 != 0) { msg(text_get_string(0xF9), 0x12, -1); state(R1); } else { msg(text_get_string(0xFA), 0x12, -1); state(R1); }
            break;
        case 7: msg(text_get_string(0xFF), 0x12, -1); state(1); break;
        case 2: case 3: case 5: case 6: case 0x100: default: msg(text_get_string(0xF4), 0x12, -1); state(1); break;
        case 4: 
            txt = text_get_string(0xFC); sprintf(D_80054B6C, D_8005AEAC, txt, text_get_string(0xFE)); YN
            ASK(D_80054B6C, 0x27, Y, N); state(2); break;
        }
    }
}
