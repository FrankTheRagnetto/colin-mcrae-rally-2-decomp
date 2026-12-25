/* UserFuncOpen - Sony library function (LIBMCRD). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
extern s8 D_80048FE8[];
extern s32 D_8004BBA0;
extern s32 D_8005A938[][4];
extern s32 D_8005A96C[];
void sys_discard_debug_print(s8 *);

void UserFuncOpen(s32 arg0) {
    s32 *p;
    s32 n;
    s32 i;

    n = D_8004BBA0 + 1;
    if (n >= 4) {
        sys_discard_debug_print(D_80048FE8);
        return;
    }
    i = 3;
    p = D_8005A938[n];
    D_8004BBA0 = n;
    D_8005A96C[n] = arg0;
    do {
        *p = 0;
        i--;
        p--;
    } while (i >= 0);
}
