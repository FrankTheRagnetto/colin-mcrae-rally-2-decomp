/* func_80042AB4 -  (a best reading, not sure) */
typedef int s32;
typedef struct { s32 fd, pos, size, buf; } Io;
typedef struct { s32 state, unk4, unk8; } Work;
s32 lseek(s32, s32, s32);
s32 read(s32, s32, s32);
extern s32 D_8004BB38;
extern Work D_8005A8CC;
extern s32 D_8005A8D0[];
extern s32 D_8005A8DC;
extern Io D_8005A8E0;
void func_80042204(void);
s32 func_800433C4(s32);
void UserFuncOpen(void (*)(void));
void _clr_card_event(void);
s32 func_80043C44(void);
void func_80043D1C(void);
s32 func_80043DF4(void);
s32 func_80043E30(void);
void _card_clear(s32);

s32 func_80042AB4(s32 *arg0) {
    s32 r;
    Io *io;
    s32 *p; Work *w;

    switch (*arg0) {
    case 0:
        D_8004BB38 = 0;
        *arg0 = 10;
        UserFuncOpen(func_80042204);
        return 0;
    case 10:
        p = D_8005A8D0;
        if (*p != 0) return 1;
        io = (Io *)(p + 4);
        do {
        } while (lseek(io->fd, io->pos, 0) != io->pos);
        _clr_card_event();
        io = &D_8005A8E0;
        do {
        } while (read(io->fd, io->buf, io->size) != 0);
        *arg0 = 30;
        break;
    case 30:
        if (func_80043DF4() == 0) return 0;
        r = func_80043C44();
        if (r != 0) {
            if (++D_8004BB38 < 4) {
                *arg0 = 10;
                break;
            }
            if (r == 4) {
                _clr_card_event();
                _card_clear(D_8005A8DC);
                *arg0 = 32;
                break;
            }
        }
        { volatile Work *w; s32 t = func_800433C4(r); do { w = &D_8005A8CC; } while (0); w->unk4 = t; }         return 1;
    case 32:
        if (func_80043E30() == 0) return 0;
        func_80043D1C();
        *arg0 = 0;
        break;
    
    }
    return 0;
}
