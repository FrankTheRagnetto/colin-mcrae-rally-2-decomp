/* SpuInitMalloc - Sony library function (LIBSPU). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern s32 D_8004B758;
extern s32 D_8004B790;
extern s32 D_8004B794;
extern s32 *D_8004B798;
s32 SpuInitMalloc(s32 arg0, s32 *arg1) {
    s32 a;
    if (arg0 > 0) {
        a = D_8004B758;
        arg1[0] = 0x40001010;
        D_8004B798 = arg1;
        D_8004B794 = 0;
        D_8004B790 = arg0;
        arg1[1] = (0x10000 << a) - 0x1010;
        return arg0;
    }
    return 0;
}
