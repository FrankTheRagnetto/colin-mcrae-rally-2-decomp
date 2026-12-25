/* SpuSetVoiceAttr - Sony library function (LIBSPU). */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct {
    u32 voice, mask;
    s16 vl, vr, ml, mr, xl, xr;
    u16 pitch, note, center, envx;
    u32 addr, loop;
    s32 am, sm, rm;
    u16 ar, dr, sr, rr, sl, adsr1, adsr2;
} Attr;
extern u16 D_8004A134[];
extern volatile u16 *D_8004B730;
void _spu_FsetRXXa(s32, u32);
u16 _spu_note2pitch(s32, s32, s32, s32);

static __inline__ void wait(void) {
    volatile s32 i;
    volatile s32 t;

    t = 1;
    i = 0;
    while (i < 2) {
        t = t * 13;
        i = i + 1;
    }
}

void SpuSetVoiceAttr(Attr *arg0) {
    s32 mask = arg0->mask;
    s32 all = mask == 0;
    s32 v;
    u16 x, m, mode;
    u16 *cn; s32 u; volatile u16 *p;

    for (v = 0, cn = D_8004A134; v < 24; v++, cn++) {
        s32 off;
        if (!(arg0->voice & (1 << v))) {
            continue;
        }
        off = v * 8;
        if (all || (mask & 0x10)) {
            D_8004B730[off + 2] = arg0->pitch;
        }
        if (all || (mask & 0x40)) {
            *cn = arg0->center;
        }
        if (all || (mask & 0x20)) {
            u16 c = *cn;
            u16 n = arg0->note;
            D_8004B730[off + 2] = _spu_note2pitch(c >> 8, c & 0xFF, n >> 8, n & 0xFF);
        }
        if (all || (mask & 1)) {
            x = arg0->vl & 0x7FFF;
            mode = 0;
            if (all || (mask & 4)) {
                switch (arg0->ml) {
                case 1:
                    mode = 0x8000;
                    break;
                case 2:
                    mode = 0x9000;
                    break;
                case 3:
                    mode = 0xA000;
                    break;
                case 4:
                    mode = 0xB000;
                    break;
                case 5:
                    mode = 0xC000;
                    break;
                case 6:
                    mode = 0xD000;
                    break;
                case 7:
                    mode = 0xE000;
                    break;
                }
            }
            if (mode) {
                s16 v = arg0->vl;
                if (v >= 0x80) {
                    x = 0x7F;
                } else if (v < 0) {
                    x = 0;
                }
            }
            D_8004B730[off] = x | mode;
        }
        if (all || (mask & 2)) {
            x = arg0->vr & 0x7FFF;
            mode = 0;
            if (all || (mask & 8)) {
                switch (arg0->mr) {
                case 1:
                    mode = 0x8000;
                    break;
                case 2:
                    mode = 0x9000;
                    break;
                case 3:
                    mode = 0xA000;
                    break;
                case 4:
                    mode = 0xB000;
                    break;
                case 5:
                    mode = 0xC000;
                    break;
                case 6:
                    mode = 0xD000;
                    break;
                case 7:
                    mode = 0xE000;
                    break;
                }
            }
            if (mode) {
                s16 v = arg0->vr;
                if (v >= 0x80) {
                    x = 0x7F;
                } else if (v < 0) {
                    x = 0;
                }
            }
            D_8004B730[off + 1] = x | mode;
        }
        if (all || (mask & 0x80)) {
            _spu_FsetRXXa(off | 3, arg0->addr);
        }
        if (all || (mask & 0x10000)) {
            _spu_FsetRXXa(off | 7, arg0->loop);
        }
        if (all || (mask & 0x20000)) {
            D_8004B730[off + 4] = arg0->adsr1;
        }
        if (all || (mask & 0x40000)) {
            D_8004B730[off + 5] = arg0->adsr2;
        }
        if (all || (mask & 0x800)) {
            x = arg0->ar;
            if (x > 0x7F) x = 0x7F;
            m = 0;
            if (all || (mask & 0x100)) {
                if (arg0->am == 5) m = 0x80;
            }
{  p = (volatile u16 *)(off * 2); p = (volatile u16 *)((s32)p + (s32)D_8004B730); u = p[4] & 0xFF; u |= (x | m) << 8; p[4] = u; }
        }
        if (all || (mask & 0x1000)) {
            x = arg0->dr;
            if (x > 0xF) x = 0xF;
            D_8004B730[off + 4] = (D_8004B730[off + 4] & 0xFF0F) | (x << 4);
        }
        if (all || (mask & 0x2000)) {
            x = arg0->sr;
            if (x > 0x7F) x = 0x7F;
            m = 0x100;
            if (all || (mask & 0x200)) {
                switch (arg0->sm) {
                case 1:
                    m = 0;
                    break;
                case 5:
                    m = 0x200;
                    break;
                case 7:
                    m = 0x300;
                    break;
                }
            }
{  p = (volatile u16 *)(off * 2); p = (volatile u16 *)((s32)p + (s32)D_8004B730); u = p[5] & 0x3F; u |= (x | m) << 6; p[5] = u; }
        }
        if (all || (mask & 0x4000)) {
            x = arg0->rr;
            if (x > 0x1F) x = 0x1F;
            m = 0;
            if (all || (mask & 0x400)) {
                switch (arg0->rm) {
                case 3:
                    m = 0;
                    break;
                case 7:
                    m = 0x20;
                    break;
                }
            }
            D_8004B730[off + 5] = (D_8004B730[off + 5] & 0xFFC0) | (x | m);
        }
        if (all || (mask & 0x8000)) {
            x = arg0->sl;
            if (x > 0xF) x = 0xF;
            { u16 t = D_8004B730[off + 4] & 0xFFF0; D_8004B730[off + 4] = t | x; }
        }
    }
    wait();
}
