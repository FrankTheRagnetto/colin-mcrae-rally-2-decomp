/* pad_read_controller - Reads one controller, also behind a multitap: prepares its vibration, works out held, new and repeating buttons, and turns stick movement into a calibrated value with a dead zone. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 out, in; } Axis;
typedef struct {
    s32 id, cur, press, rep, timer, f14;
    Axis ax[4];
    s32 dead[4];
    s32 neg[4];
    s32 pos[4];
    s32 fl;
} Pad;
typedef struct { u8 id, type; u8 d[6]; } Sub;
typedef struct { u8 id, type; Sub sub[4]; } Port;
typedef struct { u8 b[0x6C]; } Raw;
extern u8 D_80049E0C[];
extern s32 D_80049E14;
extern s32 D_80049E18;
extern s32 D_80049E1C;
extern s32 D_80049E20;
extern u8 D_80049E24;
extern Pad D_80057EC4[];
extern Raw D_80057EFC[];
extern Pad D_80058224;
extern Port D_80058294[];
s32 math_mul_fixed(s32, s32);
s32 pad_decode_raw_data(s32, u8 *, Pad *, s32);
s32 PadInfoMode(s32, s32, s32);
s32 PadGetState(s32);
s32 PadSetActAlign(s32, u8 *);
s32 PadInfoAct(s32, s32, s32);

static __inline__ void Cal(s32 id, u8 *q) { PadSetAct(id, q + 0x30, 2); }
Pad *pad_read_controller(s32 arg0) {
    s32 r = 0;
    Pad *p = &D_80057EC4[arg0];
    s32 id = ((arg0 & 1) << 4) | (arg0 / 2);
    s32 port = arg0 & 1;
    s32 slot = arg0 / 2;
    s32 old = p->cur;
    s32 type, i;
    u8 *q;

    if (arg0 >= 8) {
        return &D_80058224;
    }
    if (arg0 == 0 || arg0 == 1) {
        switch (PadGetState(id)) {
        case 6:
            { s32 on = PadInfoAct(id, 0, 4) > 0;
            p->fl = (p->fl & ~(1 << 27)) | (on << 27); }
            { s32 on = PadInfoAct(id, 1, 4) > 0;
            p->fl = (p->fl & ~(1 << 28)) | (on << 28); }
            if ((p->fl & (1 << 29)) && ++D_80049E14 < 0x79) break;
            if (PadSetActAlign(id, D_80049E0C) == 1) {
                                Cal(id, D_80057EFC[arg0].b);
                p->fl |= 1 << 29;
            }
            if (PadInfoMode(id, 2, 0)) {
                p->fl |= 1 << 30;
            } else {
                p->fl &= ~(1 << 30);
            }
            D_80049E14 = 0;
            break;
        case 0:
        case 1:
        case 2:
            p->fl &= ~(1 << 27);
            p->fl &= ~(1 << 28);
            p->fl &= ~(1 << 29);
            p->fl &= ~(1 << 30);
            break;
        case 3:
        case 4:
        case 5:
            break;
        }
    }
    q = (u8 *)&D_80058294[port];
    type = q[1] >> 4;
    p->cur = 0;
    if (q[0] != 0xFF && type == 8) {
        q = (u8 *)&D_80058294[port].sub[slot];
        type = q[1] >> 4;
        if (q[0] != 0xFF && (type == 4 || type == 2)) {
            r = pad_decode_raw_data(type, q + 2, p, arg0);
        } else {
            p->id = -1;
            p->cur = 0;
        }
    } else if (arg0 < 2 && q[0] != 0xFF && type != 8) {
        r = pad_decode_raw_data(type, q + 2, p, arg0);
    } else {
        p->id = -1;
        p->cur = 0;
    }
    p->press = (p->cur ^ old) & p->cur;
    if (p->cur & ~0xF0) {
        p->cur |= 0x10000;
    }
    { s32 d = p->cur & D_80049E18;
    if (d) {
        if (d != (old & D_80049E18)) {
            p->rep = d & ~old;
            p->timer = D_80049E1C;
        } else if (--p->timer == 0) {
            p->rep = p->cur & D_80049E18;
            p->timer = D_80049E20;
        } else {
            p->rep = 0;
        }
    } else {
        p->rep = 0;
        p->timer = 0;
    }
    }
    if (D_80049E24) {
        p->press |= p->rep;
    }
    if (type == 2 || type == 7) {
        s32 k;
        for (i = 0, k = r + 0x10000; i < 4; i++) {
            s32 v = p->ax[i].in - p->dead[i];
            if (v > 0) {
                v = math_mul_fixed(math_mul_fixed(v, p->pos[i]), k) - r;
                if (v > 0xFFFF) v = 0xFFFF;
                if (v < 0) v = 0;
            } else if (v < 0) {
                v = math_mul_fixed(math_mul_fixed(v, -p->neg[i]), k) + r;
                if (v < -0xFFFF) v = -0xFFFF;
                if (v > 0) v = 0;
            } else {
                v = 0;
            }
            p->ax[i].out = v;
        }
    }
    return p;
}
