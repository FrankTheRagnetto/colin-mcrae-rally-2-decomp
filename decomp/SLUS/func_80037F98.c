/* func_80037F98 -  (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define RCNT2 (*(volatile u16 *)0x1F801120)
typedef struct { volatile s32 st; } Irq;
typedef struct { volatile u8 data; u8 p1[3]; volatile u16 stat; u16 p6; u16 mode; volatile u16 ctrl; u16 pC; u16 baud; } Sio;
typedef struct Port { u8 p0[0xC]; struct Port *sub; struct Port *self; u8 p14[0x1C]; u8 *x30; u8 p34[3]; u8 x37, x38, x39; u8 p3A[2]; u8 *buf; u8 p40[4]; u8 n; u8 p45[0xAB]; } Port;
extern s32 (*D_80049F14)(s32);
extern u8 (*D_80049F1C)(Port *, s32);
extern void (*D_80049F20)(Port *);
extern void (*D_80049F34)(Port *);
extern void (*D_80049F38)(Port *);
extern Port *D_80049F48;
extern s32 D_80049F54;
extern s32 D_80049F6C[];
extern Irq *D_80049F88;
extern Sio *D_80049F8C;
extern s32 D_80049F90;
extern s32 D_80049F98;
extern s32 D_80059478;
extern s32 D_8005947C;
s32 _padChkRC2wait(void);
s32 _padSioRW2(Port *, u8);
s32 _padSioRW(Port *, s32);

static __inline__ void setRC2wait(s32 n) { D_80059478 = RCNT2; D_8005947C = n; }
static __inline__ s32 ack(void) {
    setRC2wait(60);
    D_80049F88->st = ~0x80;
    while (D_80049F8C->stat & 0x80) {
        if (_padChkRC2wait() != 0) {
            return 0;
        }
    }
    D_80049F8C->ctrl |= 0x10;
    return 1;
}
static __inline__ void probe(Port *p) {
    if (p->x37 == 0 && p->x38 == 0 && (p == p->self || p->x39 == 0) && *p->x30 == 0) {
        D_80049F20(p);
    }
}

s32 func_80037F98(Port *arg0) {
    s32 i, k, c, n;
    Port *p;
    Port *port = arg0;

    if (D_80049F98 != 0) {
        probe(port);
    }
    n = D_80049F98;
    if (n != 0) {
        for (i = -1; i < 4; i++) {
            if (--D_80049F90 <= 0) {
                break;
            }
            if (i >= 0) {
                { Port *b = port->sub; s32 x = i * 0xF0; probe((Port *)((u8 *)b + x)); }
            }
            c = _padSioRW2(port, D_80049F1C(port, 1));
            if (c < 0) {
                return c;
            }
            if (ack() == 0) {
                return -3;
            }
        }
    }
    p = 0;
    k = D_80049F54 == 0;
    for (; D_80049F90 >= 2; D_80049F90--) {
        if (D_80049F6C[k] < 0) {
            break;
        }
        if (D_80049F6C[k] > 0) {
            p = D_80049F48[k].sub + D_80049F6C[k] - 1;
            D_80049F34(p);
        }
        switch (D_80049F6C[k]) {
        case 4:
            D_80049F6C[k] = 3;
            break;
        case 3:
            D_80049F34(p - 1);
            D_80049F6C[k] = 1;
            break;
        case 0:
        case 1:
            p = &D_80049F48[k];
            D_80049F34(p);
            D_80049F38(p);
            D_80049F6C[k] = -1;
            break;
        }
        c = _padSioRW(port, D_80049F1C(port, n));
        if (c < 0) {
            return c;
        }
        if (ack() == 0) {
            return -3;
        }
    }
    for (D_80049F90--; D_80049F90 > 0; D_80049F90--) {
        c = _padSioRW(port, D_80049F1C(port, n));
        if (c < 0) {
            return c;
        }
        if (D_80049F8C->baud != 0x22) {
            if (ack() == 0) {
                return -3;
            }
        }
    }
    while (!(D_80049F8C->stat & 2)) {
    }
    port->buf[port->n++] = D_80049F8C->data;
    D_80049F14(0);
    return 0;
}
