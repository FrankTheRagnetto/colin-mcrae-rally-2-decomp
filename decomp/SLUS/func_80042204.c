/* func_80042204 -  (a best reading, not sure) */
#define SET(x) do { *st = x; } while (0)
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { volatile s32 p0, res, p8; volatile s32 mask; s32 chan; s32 pad14[13]; s32 seen[2]; s32 err[2]; } Card;
extern u8 D_80048E10[];
extern u32 D_8004BB30;
extern s32 D_8004BB34, D_8005A89C, D_8005A8A0;
extern Card D_8005A8CC;
void sys_discard_debug_print(u8 *);
s32 func_800433C4(s32);
void _clr_card_event(void);
s32 func_80043C44(void);
s32 func_80043D1C(void);
s32 func_80043DF4(void);
s32 func_80043E30(void);
void _card_info(s32);
void _card_clear(s32);
#define C D_8005A8CC
#define SEEN (*(C.seen + (C.chan >> 4)))
#define ERR C.err[C.chan >> 4]
#define RES(x) { s32 q = x; Card *w = &C; w->res = q; }
#define DEF RES(func_800433C4(D_8005A8A0)); SEEN = 0;

s32 func_80042204(s32 *st) {
    s32 r;

    switch (*st) {
    case 0:
        D_8005A8A0 = 0;
        D_8005A89C = 0;
        *st = 10;
        { s32 *e = &ERR; s32 t = *e; *e = 0; D_8004BB30 = t; }

    case 10:
        _clr_card_event();
        _card_info(C.chan);
        do { (*st)++; } while (0);
        break;
    case 11:
        if (func_80043DF4() == 0) return 0;
        D_8005A8A0 = r = func_80043C44();
        D_8004BB34 = SEEN;
        switch (r) {
        case 4:
            if (D_8004BB34 == 0 && D_8004BB30 < 0x80) {
                _clr_card_event();
                _card_clear(C.chan);
                SET(21);
                break;
            }
            SEEN = 1;
            RES(func_800433C4(D_8005A8A0));
            return 1;
        case 0:
            { s32 m = 1 << C.chan; if (!(C.mask & m)) D_8005A8A0 = 4; }
            SEEN = 0;
            RES(func_800433C4(D_8005A8A0));
            return 1;
        case 2:
            if (++D_8005A89C >= 3) {
                SEEN = 1;
                RES(func_800433C4(2));
                return 1;
            }
            *st = 10;
            break;
        case 1:
            if (++D_8005A89C < 17) {
                *st = 10;
                break;
            }
            RES(func_800433C4(1));
            SEEN = 0;
            return 1;
        default:
            DEF
            return 1;
        }
        break;
    case 21:
        if (func_80043E30() != 0) {
            func_80043D1C();
            SET(0);
        }
        break;
    default:
        sys_discard_debug_print(D_80048E10);
        break;
    }
    return 0;
}
