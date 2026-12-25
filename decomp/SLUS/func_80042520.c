/* MemCardAccept - Sony library function (LIBMCRD). */
typedef int s32;
typedef struct { s32 state; s32 unk4; s32 unk8; s32 unkC; s32 arg; } Work;
extern char D_80048DE8[];
extern Work D_8005A8CC;
void func_80042588();

s32 MemCardAccept(s32 arg0) {
    if (D_8005A8CC.state > 0) {
        sys_discard_debug_print(D_80048DE8);
        return 0;
    }
    D_8005A8CC.state = 2;
    D_8005A8CC.unk4 = 0;
    D_8005A8CC.unk8 = 0;
    D_8005A8CC.arg = arg0;
    UserFuncOpen(func_80042588);
    return 1;
}
