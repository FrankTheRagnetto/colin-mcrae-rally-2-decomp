/* _padSioRW2 - Sony library function (LIBPAD). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
#define RCNT2 (*(volatile u16 *)0x1F801120)
#define RCNT2_MODE (*(volatile u16 *)0x1F801124)
#define RCNT2_TARGET (*(volatile u16 *)0x1F801128)
typedef volatile struct { u8 data; u8 p1[3]; u16 stat; u16 p6; u16 mode; u16 ctrl; u16 pC; u16 baud; } Sio;
typedef struct { u8 p[0x3C]; u8 *buf; u8 p40[4]; u8 n; u8 n2; u8 q[0xA2]; u8 kind; } Port;
extern s32 D_80049F58;
typedef volatile struct { s32 stat; } Irq;
extern Irq *D_80049F88;
extern Sio *D_80049F8C;
extern s32 D_80059478;
extern s32 D_8005947C;
void _padSetRC2wait(s32);
s32 _padChkRC2wait(void);
s32 _padSioRW2(Port *arg0, u8 arg1) {
    s16 baud;
    s32 n; s32 c; s32 b; u8 *p; s32 k;
    do { p = arg0->buf; } while (0); b = *p; if (b >> 4 == 8 && arg0->n > 8) { baud = 0x22; } else { baud = 0x88; n = 0; }
    while (!(D_80049F8C->stat & 2));
    _padSetRC2wait(400);
    c = D_80049F8C->data;
    if (arg0->n != 0 || c >> 4 != 8) D_80049F8C->baud = baud;
    else D_80049F8C->baud = 0x22;
    while (!(D_80049F88->stat & 0x80)) {
        RCNT2_MODE;
        n = RCNT2;
        if (n < D_80059478) {
            if (RCNT2_TARGET != 0) n += RCNT2_TARGET;
            else n += 0x10000;
        }
        if (RCNT2_MODE & 0x200) {
            if (n - D_80059478 >= D_8005947C) return -2;
        } else {
            if ((n - D_80059478) >> 3 >= D_8005947C) return -2;
        }
    }
    if (arg0->kind != 8 && D_80049F58 == 2) {
        _padSetRC2wait(60);
        while (!_padChkRC2wait());
    }
    D_80049F8C->data = arg1;
    if (D_80049F58 == 3 && c == 0x80) {
        D_80049F88->stat = -0x81;
        D_80049F8C->ctrl |= 0x10;
    }
    n = arg0->n; arg0->n2++; if (n != 0xFF) arg0->buf[arg0->n] = c;
    arg0->n++;
    return c;
}
