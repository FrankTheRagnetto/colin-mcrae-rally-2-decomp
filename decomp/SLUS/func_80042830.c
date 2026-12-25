/* MemCardOpen - Sony library function (LIBMCRD). */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 state, f4, f8, fC, chan, fd; } Work;
extern s32 D_8005A8DC;
extern s32 D_8005A8E0;
extern u8 D_80048DE8[];
extern u8 D_80048EE4[];
extern s32 D_8005A924;
void close(s32);
s32 open(void *, s32);
void sys_discard_debug_print(u8 *);
void strcat(u8 *, s32);
void func_80042588(void);
s32 func_80043124(s32);
void MemCardSync(s32, s32, s32 *);
void func_800434C4(s32, u8 *);
void UserFuncOpen(void (*)(void));
void _clr_card_event(void);

s32 MemCardOpen(s32 chan, s32 name, s32 flag) {
    s32 res;
    s32 n;
    s32 two = 2;
    s32 fd;
    s32 *q;
    s32 *p = &D_8005A8E0;
    u8 *path;
    Work *w;

    n = 0;
    if (*p >= 0) {
        sys_discard_debug_print(D_80048EE4);
        return -1;
    }
    q = p - 1; path = (u8 *)(q + 5);
    func_800434C4(chan, path);
    strcat(path, name);
    q = p - 1; *q = chan; w = (Work *)(p - 5);
    while ((fd = open(path, 1)) < 0) {
        D_8005A924 = func_80043124(0);
        if (((s32 *)path)[-9] > 0) {
            sys_discard_debug_print(D_80048DE8);
        } else {
            ((s32 *)path)[-9] = 2;
            w->f4 = 0;
            w->f8 = 0;
            D_8005A8DC = chan;
            UserFuncOpen(func_80042588);
        }
        MemCardSync(0, 0, &res);
        func_80043124(D_8005A924);
        { s32 r = res;
        if (r == 3) continue;
        if (r == 2 && ++n < 5) continue;
        if (r == 0) res = 5; }
        return res;
    }
    close(fd);
    _clr_card_event();
    ((s32 *)path)[-4] = open(path, flag | 0x8000);
    return 0;
}
