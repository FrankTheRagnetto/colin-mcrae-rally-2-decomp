/* _card_format2 - Sony library function (LIBMCRD). */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
typedef struct { s32 state, size; u16 next; u8 name[22]; } Dir;
typedef struct { u8 b[32]; } Raw32;
typedef struct { u8 b[4]; } Raw4;
extern Dir D_8005A9EC[];
extern struct { s32 state, result, x8, mask, chan, fd; s32 pad[66]; Dir dir[15]; } D_8005A8CC;
extern struct { s32 v; u8 p[28]; } D_8005A9F0[];
extern struct { u16 v; u8 p[30]; } D_8005A9F4[];
extern s32 D_8005ABCC[];
extern u8 D_8005AC2C[];
u8 *bzero();
void _clr_card_event(void);
s32 func_80043C44(void);
s32 func_80043D1C(void);
void _card_clear(s32);
void _card_load(s32);

static inline void sum(u8 *p) {
    u8 x = 0, y;
    s32 i = 0x7E;
    do { y = x ^ *p++; x = y; } while (--i >= 0);
    *p = y;
}

static inline s32 put(s32 chan, s32 blk) {
    s32 n = 0;
    s32 r;

    sum(D_8005AC2C);
    do {
        _clr_card_event();
        _card_write(chan, blk, D_8005AC2C);
        r = func_80043D1C();
        if (r == 0) {
            break;
        }
        if (r == 4) {
            _clr_card_event();
            _card_clear(chan);
            func_80043D1C();
        }
        n++;
    } while (n < 8);
    return r;
}

s32 _card_format2(s32 arg0) {
    s32 retry = 0;
    s32 v, w;
    s32 i, r;

    v = 0xA0;
    for (i = 0; i < 15; i++) {
        Dir *d = &D_8005A9EC[i];
        bzero(D_8005AC2C, 0x80);
        bzero(d, 0x20);
        D_8005A8CC.dir[i].state = v;
        D_8005A9F0[i].v = 0;
        D_8005A9F4[i].v = 0xFFFF;
        *(Raw32 *)D_8005AC2C = *(Raw32 *)d;
            r = put(arg0, i + 1);
        if (r != 0) {
            goto end;
        }
    }
    w = -1;
    for (i = 0; i < 20; i++) {
        s32 *e = &D_8005ABCC[i];
        *e = w;
        bzero(D_8005AC2C, 0x80);
        *(Raw4 *)D_8005AC2C = *(Raw4 *)e;
            r = put(arg0, i + 16);
        if (r != 0) {
            goto end;
        }
    }
    bzero(D_8005AC2C, 0x80);
    D_8005AC2C[0] = 'M';
    D_8005AC2C[1] = 'C';
    r = put(arg0, 0);
    if (r != 0) {
        return r;
    }
    do {
        _clr_card_event();
        _card_load(arg0);
        r = func_80043C44();
        if (r == 0) {
            return 0;
        }
        retry++;
        _clr_card_event();
        _card_clear(arg0);
        func_80043D1C();
    } while (retry < 8);
end:
    return r;
}
