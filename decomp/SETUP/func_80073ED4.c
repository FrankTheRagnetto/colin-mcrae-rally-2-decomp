/* text_draw_typed - Writes a line of text letter by letter as if it were being typed, with the newest letter in a different look, until the whole line is shown. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32;
typedef struct { s32 unk0, unk4, unk8, unkC, unk10; } Ent;
extern u8 D_8007CC7C[];
extern Ent D_8007CD80[];
s32 strlen(u8 *);
s32 math_mul_fixed(s32, s32);
s32 text_measure_width(u8, u8 *);
void text_draw_string(u8, u8 *, s16, s16, s32, s32);

void text_draw_typed(s32 arg0, u8 arg1, u8 arg2, u8 *arg3, s16 arg4, s16 arg5, s32 arg6, s32 arg7, s32 arg8) {
    Ent *e = &D_8007CD80[arg0];
    s32 len, n, i;

    if (e->unkC == 2) {
        text_draw_string(arg1, arg3, arg4, arg5, arg6, arg8);
    } else if (e->unkC == 1) {
        len = strlen(arg3);
        n = math_mul_fixed(len << 16, e->unk0) >> 16;
        for (i = 0; i < n; i++) {
            D_8007CC7C[i] = arg3[i];
        }
        D_8007CC7C[n] = 0;
        text_draw_string(arg1, D_8007CC7C, arg4, arg5, arg6, arg8);
        if ((arg8 == 9 || arg8 == 0x11 || arg8 == 0x21) && n < len) {
            s16 x = arg4 + text_measure_width(arg1, D_8007CC7C);
            D_8007CC7C[0] = arg3[n];
            D_8007CC7C[1] = 0;
            text_draw_string(arg2, D_8007CC7C, x, arg5, arg7, arg8);
        }
    }
}
