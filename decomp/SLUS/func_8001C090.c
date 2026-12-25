/* text_register_font - Makes a loaded letter style ready to use: finds its parts in memory and marks it as available under a given number. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 p[3]; s32 off; } N;
typedef struct { s32 id; u32 n; u8 p[0x10]; u8 tab[0x200]; N list[1]; } F;
typedef struct { F *f; N *list; s32 size; u8 *tab; s32 base; u8 on; } T;
extern T *D_80049240;
extern u32 D_80049244;

void text_register_font(F *arg0, s32 arg1, u32 arg2) {
    u16 i;

    if (arg2 < D_80049244 && arg0 != NULL && arg1 != 0) {
        D_80049240[arg2].base = (s32)arg0;
        D_80049240[arg2].size = arg1;
        D_80049240[arg2].f = (F *)D_80049240[arg2].base;
        if (D_80049240[arg2].f->n != 0) {
{ u8 *p = (u8 *)D_80049240[arg2].base; p += 0x18; D_80049240[arg2].tab = p; p += 0x200; D_80049240[arg2].list = (N *)p; }
            for (i = 0; i < D_80049240[arg2].f->n; i++) {
s32 b = D_80049240[arg2].base; b += D_80049240[arg2].list[i].off; D_80049240[arg2].list[i].off = b;
}
            D_80049240[arg2].on = 1;
        }
    }
}
