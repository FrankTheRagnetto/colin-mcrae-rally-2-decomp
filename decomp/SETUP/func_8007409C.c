/* text_draw_highlight_sweep - Writes a line of text whose look changes from left to right: the part already reached is in one font and colour, the rest in another. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 frac; s32 f4, f8; s32 mode; s32 f10; } T;
extern u8 D_8007CC7C[];
extern T D_8007CD80[];
s32 strlen(u8 *);
s32 math_mul_fixed(s32, s32);
s32 text_measure_width(u8, u8 *);
void text_draw_string(u8, u8 *, s16, s16, u8 *, s32);
void text_draw_highlight_sweep(s32 arg0, u8 arg1, u8 arg2, u8 *arg3, s16 arg4, s16 arg5, u8 *arg6, u8 *arg7, s32 arg8) {
    T *t = &D_8007CD80[arg0];
    s32 len, n, i;
    if (t->mode == 2) {
        text_draw_string(arg1, arg3, arg4, arg5, arg6, arg8);
    } else if (t->mode == 1) {
        len = strlen(arg3);
        n = math_mul_fixed(len << 16, t->frac) >> 16;
        for (i = 0; i < n; i++) D_8007CC7C[i] = arg3[i];
        D_8007CC7C[n] = 0;
        text_draw_string(arg1, D_8007CC7C, arg4, arg5, arg6, arg8);
        if (n < len) {
            arg4 += text_measure_width(arg1, D_8007CC7C);
            for (i = n; i < len; i++) D_8007CC7C[i - n] = arg3[i];
            D_8007CC7C[len - n] = 0;
            text_draw_string(arg2, D_8007CC7C, arg4, arg5, arg7, arg8);
        }
    }
}
