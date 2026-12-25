/* MemCardExist - Sony library function (LIBMCRD). */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 x0, x4, x8, xC, x10; } S;
extern S D_8005A8CC;
extern u8 D_80048DE8[];
void func_80042204(void);
void UserFuncOpen(void (*)(void), s32);
void sys_discard_debug_print(u8 *, s32);

s32 MemCardExist(s32 arg0) {
    if (D_8005A8CC.x0 > 0) {
        sys_discard_debug_print(D_80048DE8, arg0);
        return 0;
    }
    D_8005A8CC.x0 = 1;
    D_8005A8CC.x4 = 0;
    D_8005A8CC.x8 = 0;
    D_8005A8CC.x10 = arg0;
    UserFuncOpen(func_80042204, arg0);
    return 1;
}
