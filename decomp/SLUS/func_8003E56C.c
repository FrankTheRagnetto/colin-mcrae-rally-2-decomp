/* PadGetState - Sony library function (LIBPAD). */
typedef int s32; typedef unsigned char u8;
typedef struct S {
    u8 p0[0x10]; struct S *self; u8 p1[0x1C]; u8 *buf; u8 p2[3]; u8 a, b, c; u8 p3[0xF]; u8 state;
} S;
extern S *(*D_80049F28)(void);

s32 PadGetState(void) {
    S *p = D_80049F28();

    if (p->a || p->b || (p != p->self && p->c) || *p->buf) {
        switch (p->state) {
        case 2:
            return 1;
        case 3:
            return 1;
        case 6:
            return 4;
        }
    }
    return p->state;
}
