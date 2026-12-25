/* MemCardCreateFile - Sony library function (LIBMCRD). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern u8 D_80048F8C[];
extern s32 D_8005A8CC[];
s32 func_800433C4(s32);

s32 MemCardCreateFile(s32 arg0, s32 arg1, s32 arg2) {
    s32 sp10[8];
    s32 r;

    if (((volatile s32 *)D_8005A8CC)[0] != 0) {
        sys_discard_debug_print(D_80048F8C);
        return -1;
e7:
        return 7;
e4:
        return 4;
e6:
        return 6;
    }
    func_800434C4(arg0, sp10);
    do {
    strcat(sp10, arg1); ((volatile s32 *)D_8005A8CC)[3] |= 1 << arg0; } while (0);
    r = _card_create2(arg0, arg1, arg2);
    if (r != 0) {
        if (r == -1) goto e7;
        if (r == -2) goto e4;
        if (r == -3) goto e6;
        if (r != 4) return func_800433C4(r);
        return 2;
    }
    return 0;
}
