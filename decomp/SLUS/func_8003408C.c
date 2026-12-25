/* sys_register_cleanup - Adds a clean-up job to a list of at most 40, to be run when that part of the game closes; the same job is never added twice. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern s32 D_80049ECC;
extern s32 D_800584F8[];
s32 sys_register_cleanup(s32 arg0) {
    s32 i;
    s32 n;

    if (arg0 == 0) return -1;
    for (i = 0; i < D_80049ECC; i++) {
        if (arg0 == D_800584F8[i]) goto found;
    }
    n = D_80049ECC;
    if (n >= 0x28) goto full;
    D_800584F8[n] = arg0;
    D_80049ECC = n + 1;
    return n;
found:
    return i;
full:
    return -1;
}
