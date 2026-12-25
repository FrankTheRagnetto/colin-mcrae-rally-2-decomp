/* MemCardGetDirentry - Sony library function (LIBMCRD). */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct { s32 state, unk4, unk8, unkC; } Work;
typedef struct { char name[20]; s32 attr, size; void *next; s32 head; char system[4]; } Dirent;
extern char D_80048DE8[];
extern char D_80048F8C[];
extern Work D_8005A8CC;
extern s32 D_8005A8DC;
extern s32 D_8005A924;
Dirent *firstfile_v2(char *, Dirent *);
Dirent *nextfile(Dirent *);
void strcat(char *, char *);
void func_80042588(void);
s32 func_80043124(s32);
s32 MemCardSync(s32, s32, s32 *);
s32 func_800433C4(s32);
void func_800434C4(s32, char *);
void UserFuncOpen(void (*)(void));
void _clr_card_event(void);
s32 func_80043D1C(void);

static inline s32 accept(Work *w, s32 chan, s32 two) {
    if (w->state > 0) {
        sys_discard_debug_print(D_80048DE8);
        return 0;
    }
    w->state = two;
    w->unk4 = 0;
    w->unk8 = 0;
    D_8005A8DC = chan;
    UserFuncOpen(func_80042588);
    return 0;
}

s32 MemCardGetDirentry(s32 arg0, char *arg1, Dirent *arg2, s32 *arg3, s32 arg4, s32 arg5) {
    char path[0x20];
    Dirent d;
    s32 r;
    s32 i, n, tries;
    s32 two = 2;
    Work *w = &D_8005A8CC;
    Work *q; s32 *out = arg3; s32 ch; s32 v;
    Dirent *p;

v = w->state; if (v) p = 0; ch = arg0; if (v != 0) {
        sys_discard_debug_print(D_80048F8C);
        return -1;
    }
    if (arg2) p = 0; else i = 0; func_800434C4(ch, path);
    strcat(path, arg1);
    tries = 0; if (arg0) p = 0;
    i = 0;
    r = 0;
    w->unkC |= 1 << arg0;
    if (arg0) p = 0;
    n = 0;
    if (arg4 + arg5 > 0) {
        if (arg2) p = 0;
        q = w;
        do {
            if (i == 0) {
                do {
                    _clr_card_event();
                    p = firstfile_v2(path, &d);
                    if (p != 0) goto got;
                    r = func_800433C4(func_80043D1C());
                    if (r == 0) goto got;
                } while (++tries < 4);
                if (arg0) p = 0;
                D_8005A924 = func_80043124(0);
                MemCardSync(accept(q, arg0, two), 0, &r);
                func_80043124(D_8005A924);
                return r;
got:;
            } else {
                p = nextfile(&d);
            }
            if (p == 0) break;
            if (i >= arg4 && arg2 != 0) {
                arg2[n] = d;
                n++;
            }
            i++;
        } while (i < arg4 + arg5);
    }
    if (out != 0) *out = n;
    return 0;
}
