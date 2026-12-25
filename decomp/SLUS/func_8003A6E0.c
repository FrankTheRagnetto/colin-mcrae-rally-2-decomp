/* SpuSetTransferStartAddr - Sony library function (LIBSPU). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern volatile u16 D_8004B748;
extern s32 D_8004B758;
s32 _spu_FsetRXXa(s32, s32);
s32 SpuSetTransferStartAddr(s32 arg0) {
    if (arg0 < 0x1010 || arg0 > 0x7FFF8) {
        return 0;
    }
    D_8004B748 = _spu_FsetRXXa(-1, arg0);
    return D_8004B748 << D_8004B758;
}
