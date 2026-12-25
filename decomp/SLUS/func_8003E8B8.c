/* PadInfoAct - Sony library function (LIBPAD). */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 a[5]; } Act;
typedef struct { u8 p0[4]; Act *act; u8 p8[0xE1]; u8 n; } Port;
extern Port *(*D_80049F28)(s32);

s32 PadInfoAct(s32 arg0, s32 arg1, s32 arg2) {
    Port *p = D_80049F28(arg0);
    Act *a;

    if (arg1 < 0) {
        return p->n;
    }
    if (arg1 < p->n) {
        a = &p->act[arg1];
        switch (arg2) {
        case 1:
            return a->a[0];
        case 2:
            return a->a[1];
        case 3:
            return a->a[2];
        case 4:
            return a->a[3];
        case 5:
            return a->a[4];
        }
    }
    return 0;
}
