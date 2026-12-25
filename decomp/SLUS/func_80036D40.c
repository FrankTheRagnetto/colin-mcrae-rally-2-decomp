/* _padSioRW - Sony library function (LIBPAD). */
typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef int s32;
typedef struct { volatile u8 data; u8 p[3]; volatile u16 stat; u16 x6; u16 mode; volatile u16 ctrl; u16 xC; u16 baud; } Sio;
typedef struct { u8 p[0x3C]; u8 *rx; volatile u8 *tx; u8 len; u8 cnt; } Pad;
typedef struct { volatile s32 st; } Irq;
extern Irq *D_80049F88;
extern Sio *D_80049F8C;
extern s32 D_80059478;
extern s32 D_8005947C;
extern s32 D_80059480;
s32 _padChkRC2wait(void);

s32 _padSioRW(Pad *p, s32 n) {
    s32 c; s32 baud;
    s32 k;

    if (n < 0) {
        c = D_80049F8C->data;
        p->len = 0xFF;
        p->cnt = 1;
        *p->tx = ~n;
        while (!(D_80049F8C->stat & 1)) {
        }
        while (_padChkRC2wait() == 0) {
        }
        D_80049F8C->data = ~n;
        goto out;
    }
k = *p->rx; baud = 0x88; if ((k >> 4) == 8 && p->len >= 9) baud = 0x22;
    D_8005947C = 0x1AE;
    D_80059478 = *(volatile u16 *)0x1F801120;
    D_80059480 = *(volatile u16 *)0x1F801124;
    while (!(D_80049F8C->stat & 2)) {
    }
    D_80049F8C->baud = baud;
    c = D_80049F8C->data;
    while (!(D_80049F88->st & 0x80)) {
        if (_padChkRC2wait() != 0) {
            return -20;
        }
    }
    D_80049F8C->data = n;
    if (baud == 0x22) {
        D_80049F88->st = ~0x80;
        D_80049F8C->ctrl |= 0x10;
    }
    p->cnt++;
    p->rx[p->len] = c;
    p->len++;
out:
    return c;
}
