/* text_select_font - Chooses the letter style, colour and see-through mode for the letters drawn next. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 p[0xC]; s16 x, y; u8 q[4]; s16 cx, cy; } I;
typedef struct { s32 a, b; I *img; s32 c[3]; } T;
extern T *D_80049240;
extern T *D_80049248;
extern s32 D_8004924C;
extern s32 D_80049250;
extern s32 D_80049254;
#define TP(abr, x, y) (((abr & 3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3C0) >> 6) | (((y) & 0x200) << 2) | 0xE1000200)

void text_select_font(u8 arg0, u8 *arg1) {
    I *im;
    s32 abr;
    T *t;

    t = &D_80049240[arg0];
    D_80049248 = t;
    im = t->img;
    D_80049254 = (arg1[0] >> 1) | ((arg1[1] >> 1) << 8) | ((arg1[2] >> 1) << 16) | 0x64000000;
    D_80049250 = ((im->cy << 6) | ((im->cx >> 4) & 0x3F)) << 16;
    abr = arg1[3];
    if (abr == 0xFF) {
        s32 x, y;
        y = im->y;
        x = im->x;
        D_8004924C = TP(0, x, y);
    } else {
        s32 x, y;
        D_80049254 |= 0x2000000;
        y = im->y;
        x = im->x;
        D_8004924C = TP(abr, x, y);
    }
}
