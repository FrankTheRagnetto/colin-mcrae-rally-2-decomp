/* MemCardReadData - Sony library function (LIBMCRD). */
typedef int s32;
typedef struct { s32 state, unk4, unk8, unkC, unk10, fd, a, b, c; } Work;
extern char D_80048DE8[], D_80048F0C[], D_80048F30[], D_80048F5C[];
extern s32 D_8005A8E0;
extern s32 func_80042AB4();
s32 MemCardReadData(s32 arg0, s32 arg1, s32 arg2) {
    s32 *p = &D_8005A8E0;
    Work *w;
    if (*p < 0) {
        sys_discard_debug_print(D_80048F0C);
        return 0;
    }
    do { w = (Work *)((char *)p - 0x14); } while (0);
    if (p[-5] > 0) {
        sys_discard_debug_print(D_80048DE8);
        return 0;
    }
    if (arg2 & 0x7F) {
        sys_discard_debug_print(D_80048F30);
        return 0;
    }
    if (arg1 & 0x7F) {
        sys_discard_debug_print(D_80048F5C);
        return 0;
    }
    p[-5] = 5;
    w->unk4 = 0;
    w->unk8 = 0;
    w->a = arg1;
    w->c = arg0;
    w->b = arg2;
    UserFuncOpen(func_80042AB4);
    return 1;
}
