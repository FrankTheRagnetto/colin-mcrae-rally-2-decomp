/* MemCardWriteData - Sony library function (LIBMCRD). */
typedef int s32;
typedef struct { s32 state; s32 unk4; s32 unk8; s32 unkC; s32 x10; s32 fd; s32 x18; s32 x1C; s32 x20; } Work;
extern char D_80048DE8[];
extern char D_80048F0C[];
extern char D_80048F30[];
extern char D_80048F5C[];
extern s32 D_8005A8E0;
void func_80042D1C();
void UserFuncOpen();
void sys_discard_debug_print();


s32 MemCardWriteData(s32 arg0, s32 arg1, s32 arg2) {



    s32 *fd = &D_8005A8E0;
    Work *w;
    if (*fd < 0) {
        sys_discard_debug_print(D_80048F0C);
        return 0;
    }
    w = (Work *)(fd - 5);
    if (fd[-5] > 0) {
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

    fd[-5] = 6;
    w->unk4 = 0;
    w->unk8 = 0;
    w->x18 = arg1;
    w->x20 = arg0;
    w->x1C = arg2;
    UserFuncOpen(func_80042D1C);
    return 1;
}
