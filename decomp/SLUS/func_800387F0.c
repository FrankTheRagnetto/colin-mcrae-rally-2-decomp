/* func_800387F0 -  (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 p0[0x28]; u8 *a; u8 *b; u8 p30[4]; u8 na; u8 p35; u8 nb; u8 mode; u8 p38[0xD]; u8 idx; u8 p46[0x11]; u8 t[6]; } P;
u8 func_800387F0(P *arg0) {
    s32 i = arg0->idx - 3;
    switch (arg0->mode) {
    case 0:
        if (i < 6 && arg0->t[i] == 0) return 0;
        return i < arg0->na ? arg0->a[i] : 0;
    case 0x4D:
        return i < arg0->nb ? arg0->b[i] : 0xFF;
    default:
        return i < arg0->nb ? arg0->b[i] : 0;
    }
}
