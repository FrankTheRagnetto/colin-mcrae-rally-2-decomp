/* func_80042588 -  (a best reading, not sure) */
typedef int s32;
#define SET(x) *st = x

typedef struct { volatile s32 state, result, x8, mask, chan; } Work;
extern s32 D_8005A8A4;
extern s32 D_8005A8A8;
extern s32 D_8005A8AC;
extern s32 D_8005A8B0;
extern s32 D_8005A8B4;
extern Work D_8005A8CC;
extern s32 D_8005A8DC;
void func_80042204();
s32 func_800433C4(s32);
void UserFuncOpen();
void _clr_card_event(void);
s32 func_80043C44(void);
s32 func_80043D1C(void);
s32 func_80043DF4(void);
s32 func_80043E30(void);
void _card_info(s32);
void _card_clear(s32);
void _card_load(s32);

s32 func_80042588(s32 *st) {
    s32 r;

    switch (*st) {
    case 0:
        D_8005A8A8 = 0;
        D_8005A8AC = 0;
        D_8005A8A4 = 0;
        D_8005A8B4 = 0;
        D_8005A8B0 = 0;
        do { (*st)++; } while (0);
    case 1:
        UserFuncOpen(func_80042204);
        SET(10);
        break;
    case 10:
        
        r = D_8005A8CC.result; switch (r) {
        case 3: {
            Work *w = &D_8005A8CC; D_8005A8B4 = 1; w->mask = D_8005A8CC.mask | (1 << D_8005A8CC.chan);
            _clr_card_event();
            _card_clear(D_8005A8CC.chan);
            SET(21);
            break; }
        case 0:
            SET(30);
            break;
        case 1:
        default:
            return 1;
        }
        break;
    case 21:
        if (func_80043E30() == 0) {
            break;
        }
        func_80043D1C();
        SET(30);
    case 30:
        _clr_card_event();
        _card_load(D_8005A8DC);
        (*st)++;
        break;
    case 31:
        if (func_80043DF4() == 0) {
            return 0;
        }
        switch (D_8005A8B0 = r = func_80043C44()) {
        case 0:
{ s32 r = 0; if (D_8005A8B4 != 0) r = 3; { Work *w = &D_8005A8CC; w->result = r; } }

            return 1;
        case 4:
            _clr_card_event();
            _card_info(D_8005A8DC);
            SET(50);
            break;
        case 2:
            SET(1);
            break;
        case 1:
            if (++D_8005A8A8 < 17) {
                SET(30);
                break;
            }
        default:
            { s32 r = func_800433C4(D_8005A8B0); Work *w = &D_8005A8CC; w->result = r; }

            return 1;
        }
        break;
    case 50:
        if (func_80043DF4() == 0) {
            return 0;
        }
        r = func_80043C44(); D_8005A8B0 = r; if (r == 0) { { Work *w = &D_8005A8CC; w->result = 4; } return 1; } SET(1); break;
        SET(1);
        break;
    }
    return 0;
}
