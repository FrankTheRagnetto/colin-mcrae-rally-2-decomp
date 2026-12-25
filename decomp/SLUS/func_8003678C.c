/* _padIntPad - Sony library function (LIBPAD). */
typedef unsigned short u16; typedef int s32;
typedef struct { u16 pad[5]; u16 unkA; u16 unkC; u16 unkE; } Q;
typedef struct { s32 w[60]; } R;
extern void (*D_80049F14)(s32);
extern R *D_80049F48;
extern s32 D_80049F4C, D_80049F54, D_80049F58, D_80049F5C, D_80049F64, D_80049F68, D_80049F84;
extern Q *D_80049F8C;
extern s32 D_80059484[];
extern s32 D_80059488[];
s32 _padInitSioMode(R *);
void func_80036C50(R *);

s32 _padIntPad(void) {
    if (D_80049F8C->unkA & 2) {
        D_80049F8C->unkA = 0;
        return 0;
    }
    D_80049F84 = 1;
    if (D_80049F64 != 0 && D_80059484[0] < 0x96) {
        D_80059484[0]++;
    }
    if (D_80049F68 == 0 && D_80059488[0] < 0x96) {
        D_80059488[0]++;
    }
    if (D_80049F4C != 0 && D_80049F64 <= D_80049F68) {
        D_80049F58 = 0;
        D_80049F54 = D_80049F64;
        if (_padInitSioMode(&D_80049F48[D_80049F54]) == 0) {
            D_80049F14(0xFFFF);
        }
        D_80049F5C = 0;
        while (D_80049F68 >= D_80049F54) {
            func_80036C50(&D_80049F48[D_80049F54]);
        }
        D_80049F8C->unkE = 0x88;
    }
    return 0;
}
