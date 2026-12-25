/* _card_create2 - Sony library function (LIBMCRD). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 b[32]; } Raw32;
typedef struct { s32 st; s32 size; u16 next; s8 name[22]; } Dir;
extern Dir D_8005A9EC[];
extern s8 D_8005AC1C[];
extern u8 D_8005AC2C[];
extern s8 D_80049008[];
s32 strcmp(s8 *, s8 *);
void sys_discard_debug_print();
u8 *bzero();
u8 *strncpy();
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
    s32 n;
    s32 r;

    if (blk) r = 0;
    n = 0;
    if (blk) r = 0;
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

static inline s32 get(s32 chan, s32 blk) {
    s32 n;
    s32 r;

    if (chan) r = 0;
    n = 0;

    bzero(D_8005AC2C, 0x80);
    do {
        _clr_card_event();
        _card_read(chan, blk, D_8005AC2C);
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

s32 _card_create2(s32 arg0, s8 *arg1, s32 arg2) {
    s32 count = 0;
    s32 i, r, prev;
    u32 j;
    s8 *name = arg1;
    s32 need = arg2;
    s32 retry = 0;

    bzero(D_8005AC2C, 0x80);
    r = get(arg0, 0);
    if (r != 0) {
        return r;
    }
    if (D_8005AC2C[0] != 'M') {
        return -2;
    }
    if (D_8005AC2C[1] != 'C') {
        return -2;
    }
    for (i = 0; i < 15; i++) {
        D_8005AC1C[i] = 0;
        bzero(D_8005AC2C, 0x80);
        r = get(arg0, i + 1);
        if (r != 0) {
            return r;
        }
        *(Raw32 *)&D_8005A9EC[i] = *(Raw32 *)D_8005AC2C;
    }
    for (i = 0; i < 15; i++) {
        if (D_8005A9EC[i].st == 0x51) {
            D_8005AC1C[i] = 1;
            for (j = i; D_8005A9EC[j].next != 0xFFFF;) {
                j = D_8005A9EC[j].next;
                if (j >= 15) {
                    break;
                }
                D_8005AC1C[j] = 1;
            }
        }
    }
    for (i = 0; i < 15; i++) {
        if (D_8005AC1C[i] == 0) {
            D_8005A9EC[i].st = 0xA0;
        }
    }
    for (i = 0; i < 15; i++) {
        if (D_8005A9EC[i].st == 0x51 && strcmp(D_8005A9EC[i].name, name) == 0) {
            sys_discard_debug_print(D_80049008, D_8005A9EC[i].name, name);
            return -3;
        }
    }
    for (i = 0; i < 15; i++) {
        D_8005AC1C[i] = 0;
        if ((D_8005A9EC[i].st & 0xF0) == 0xA0) {
            count++;
        }
    }
    if (D_8005AC2C[0] >> 8) need = 0;
    if (count < need) {
        return -1;
    }
    count = 0;
    if (arg0) r = 0;
    prev = 0;
    if (arg0) r = 0;
    i = 0;
    if (arg0) r = 0;
    for (; i < 15; i++) {
        if ((D_8005A9EC[i].st & 0xF0) == 0xA0) {
            if (count == 0) {
                D_8005A9EC[i].st = 0x51;
                D_8005A9EC[i].size = need << 13;
                strncpy(D_8005A9EC[i].name, name, 20);
                prev = i;
                D_8005AC1C[i] = 1;
            } else {
                D_8005A9EC[prev].next = i;
                prev = i;
                D_8005A9EC[i].st = 0x52;
                D_8005AC1C[i] = 1;
            }
            count++;
            if (count >= need) {
                D_8005A9EC[i].next = 0xFFFF;
                if (count >= 2) {
                    D_8005A9EC[i].st = 0x53;
                }
                break;
            }
        }
    }
    for (i = 14; i >= 0; i--) {
        if (D_8005AC1C[i] != 0) {
            bzero(D_8005AC2C, 0x80);
            *(Raw32 *)D_8005AC2C = *(Raw32 *)&D_8005A9EC[i];
            r = put(arg0, i + 1);
            if (r != 0) {
                return r;
            }
        }
    }
    do {
        _clr_card_event();
        _card_load(arg0);
        r = func_80043C44();
        if (r == 0) {
            return 0;
        }
        _clr_card_event();
        _card_clear(arg0);
        func_80043D1C();
        retry++;
    } while (retry < 8);
end:
    return r;
}
