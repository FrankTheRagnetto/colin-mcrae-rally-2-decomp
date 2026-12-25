/* func_80042D1C -  (a best reading, not sure) */
typedef int s32;
extern s32 D_8004BB3C;
typedef struct { volatile s32 unk0, unk4; } Work;
extern Work D_8005A8CC;
extern s32 D_8005A8D0[];
extern s32 D_8005A8DC;
extern s32 D_8005A8E0[];
void func_80042204(void);
s32 lseek(s32, s32, s32);
s32 write(s32, s32, s32);
s32 func_800433C4(s32);
void UserFuncOpen(void (*)(void));
void _clr_card_event(void);
s32 func_80043C44(void);
void func_80043D1C(void);
s32 func_80043DF4(void);
s32 func_80043E30(void);
void _card_clear(s32);

s32 func_80042D1C(s32 *arg0) {
    s32 *p;
    s32 r;
    Work *w;

    switch (*arg0) {
    case 0:
        D_8004BB3C = 0;
        UserFuncOpen(func_80042204);
        *arg0 = 10;
        break;
    case 10:
        if (D_8005A8D0[0] != 0) return 1;
        p = D_8005A8D0 + 4;
        while (lseek(p[0], p[1], 0) != p[1]);
        _clr_card_event();
        p = D_8005A8E0;
        while (write(p[0], p[3], p[2]) != 0);
        *arg0 = 30;
        break;
    case 30:
        if (func_80043DF4() == 0) return 0;
        r = func_80043C44();
        if (r != 0) {
            if (++D_8004BB3C < 4) {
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
        w = &D_8005A8CC;
        w->unk4 = func_800433C4(r);
        return 1;
    case 32:
        if (func_80043E30() == 0) return 0;
        func_80043D1C();
        *arg0 = 0;
        break;
    default:
        return 0;
    }
    return 0;
}
