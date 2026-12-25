/* car_fade_lamps - Makes each lamp glow up quickly when switched on and die down more slowly when switched off, instead of changing at once. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad0[0x90]; u8 a[4]; u8 b[4]; u8 maskA; u8 maskB; u8 merge; } Pad;
extern Pad *D_800D8F2C[];

void car_fade_lamps(s32 arg0) {
    Pad *p = D_800D8F2C[arg0];
    s32 i;
    s32 v;

    for (i = 0; i < 4; i++) {
        v = p->a[i];
        if ((p->maskA >> i) & 1) {
            v += 0x80;
            if (v >= 0x100) v = 0xFF;
        } else {
            v -= 0x50;
            if (v < 0) v = 0;
        }
        p->a[i] = v;
        v = p->b[i];
        if ((p->maskB >> i) & 1) {
            v += 0x80;
            if (v >= 0x100) v = 0xFF;
        } else {
            v -= 0x50;
            if (v < 0) v = 0;
        }
        p->b[i] = v;
    }
    if (p->merge) {
        if (p->a[0] < p->a[1]) p->a[0] = p->a[1];
        else p->a[1] = p->a[0];
        if (p->b[0] < p->b[1]) p->b[0] = p->b[1];
        else p->b[1] = p->b[0];
    }
}
