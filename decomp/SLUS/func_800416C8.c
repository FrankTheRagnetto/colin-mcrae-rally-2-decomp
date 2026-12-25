/* _spu_FsetRXX - Sony library function (LIBSPU). */
typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
extern u16 *D_8004B730;
extern s32 D_8004B758;

void _spu_FsetRXX(s32 arg0, u32 arg1, s32 arg2) {
    if (arg2 == 0) {
        D_8004B730[arg0] = arg1;
    } else {
        D_8004B730[arg0] = arg1 >> D_8004B758;
    }
}
