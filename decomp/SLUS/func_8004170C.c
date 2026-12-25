/* _spu_FsetRXXa - Sony library function (LIBSPU). */
typedef int s32; typedef unsigned int u32; typedef unsigned short u16; typedef short s16;
extern u16 *D_8004B730;
extern s32 D_8004B754;
extern s32 D_8004B758;
extern u32 D_8004B75C;
extern u32 D_8004B760;
u32 _spu_FsetRXXa(s32 arg0, u32 arg1) {
    u32 t; u16 v;
    if (D_8004B754 != 0 && arg1 % D_8004B75C != 0) {
        arg1 += D_8004B75C;
        arg1 &= ~D_8004B760;
    }
    t = arg1 >> D_8004B758; v = t;
    switch (arg0) {
    case -1: return v;
    case -2: return arg1;
    default: D_8004B730[arg0] = t; return arg1;
    }
}
