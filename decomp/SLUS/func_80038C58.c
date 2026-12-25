/* func_80038C58 -  (a best reading, not sure) */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct Pad {
    u8 pad0[0x14]; s32 p14; s32 (*fn)(struct Pad *); u8 pad1C[0x14]; u8 *out; u8 b34, b35, b36, b37; s32 p38; volatile u8 *in;
    u8 pad40[4]; volatile u8 b44; u8 b45; u8 b46; u8 b47, b48, b49, b4A, pad4B[5]; u8 b50; u8 pad51[0x97]; u8 bE8;
} Pad;
extern void (*D_80049F18)();
s32 _padRecvAtLoadInfo(Pad *);

void func_80038C58(Pad *p) {
    s32 i, r;
    s32 old;
    u8 m;

    if (!(p->in[0] & 0xF0)) {
        p->out[0] = 0xFF;
        p->out[1] = 0;
        p->bE8 = 0;
        p->b35 = 0;
        D_80049F18();
        return;
    }
    old = p->bE8;
    if ((p->bE8 = p->in[0] >> 4) == 15) {
        p->bE8 = old;
    } else {
        p->out[0] = 0;
        p->out[1] = p->in[0];
        i = 2;
        r = i < p->b44;
        p->b35 = p->b44;
        if (r) do { p->out[i] = p->in[i]; i++; } while (i < p->b44);
    }
    if ((p->in[1] == 0 && (p->b46 != 1 || p->p14 != 0) && p->b50 == 0) || p->bE8 != old) D_80049F18(p);
    p->b4A = 0;
    m = p->b46;
     if (m == 0xFF || (m != 0 && p->b37 == 0)) return;
    if ((u8)(m - 2) < 0xFC && p->in[0] != 0xF3) {
        D_80049F18(p);
        return;
    }
    switch (p->b46) {
    case 0:
        p->b49 = 1;
        p->b46++;
        break;
    case 1:
        p->b47 = 0;
        p->b46++;
        break;
    case 0xFE:
        p->b46 = 0xFF;
        break;
    default:
        if (p->fn != 0) p->b46 += p->fn(p);
        else p->b46 += _padRecvAtLoadInfo(p);
         break;
    }
}
