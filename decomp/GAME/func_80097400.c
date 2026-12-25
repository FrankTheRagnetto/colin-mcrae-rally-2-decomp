/* car_store_impact - Remembers a knock so the same dents can be rebuilt later; up to 20 are kept, and when full the weakest one makes room for a stronger one. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V3;
typedef struct { u8 vol, kind, slip; s8 px, py, pz, dx, dy, dz, vx, vy, vz, next; } Snd;
typedef struct { Snd e[20]; u8 cnt, head; } Bank;
typedef struct { Bank other, bank; u8 pad[0x52]; u8 off; u8 more; } Slot;
typedef struct { u8 pad[0xABA]; s8 id; } Car;
typedef struct { V3 vel, pos, dir; s32 slip, vol; u8 kind; Car *car; } Src;
typedef struct { u8 b[0x25F]; } Raw;
extern Raw *D_800D6F64;
extern Src D_800DB5F4;
s32 math_mul_fixed(s32, s32);
s32 math_reciprocal_fixed(s32);
void math_scale_vector(V3 *, V3 *, s32);
void car_unpack_impact(Snd *);
#define PUT(f, v) k = (v) >> 16; if (k > 0x7F) k = 0x7F; else if (k < -0x7F) k = -0x7F; e->f = k

void car_store_impact(void) {
    V3 d, t;
    Snd tmp;
    Snd *e, *p, *last, *prev, *bprev;
    Bank *b;
    s32 k, min, id;
    u8 vol;

    e = 0;
    id = D_800DB5F4.car->id;
    b = (Bank *)&D_800D6F64[id].b[0x106];
    k = math_mul_fixed(D_800DB5F4.vol, 0xFF0000) >> 16;
    if (k > 0xFF) k = 0xFF;
    vol = k;
    if (D_800D6F64[id].b[0x25E] == 0) {
        if (b->cnt < 20) {
            if (b->cnt != 0) b->e[b->cnt - 1].next = b->cnt;
            e = &b->e[b->cnt];
            b->cnt++;
        } else {
            prev = 0;
            last = 0;
            bprev = 0;
            p = &b->e[b->head];
            min = 1000;
            while (p != 0) {
                if (p->vol < min) {
                    min = p->vol;
                    e = p;
                    bprev = prev;
                }
                if (p->next == -1) {
                    last = p;
                    p = 0;
                } else {
                    prev = p;
                    p = &b->e[p->next];
                }
            }
            if (e != 0) {
                if (min < vol) {
                    if (e != last) {
                        if (bprev == 0) {
                            last->next = b->head;
                            b->head = e->next;
                        } else {
                            last->next = bprev->next;
                            bprev->next = e->next;
                        }
                        e->next = -1;
                    }
                } else {
                    e = 0;
                }
            }
        }
    }
    if (e == 0) e = &tmp;
    e->vol = vol;
    math_scale_vector(&t, &D_800DB5F4.vel, math_mul_fixed(math_reciprocal_fixed(0xA0000), 0x7F0000));
    PUT(vx, t.x);
    PUT(vy, t.y);
    PUT(vz, t.z);
    math_scale_vector(&d, &D_800DB5F4.pos, 0x7F0000);
    PUT(px, d.x);
    PUT(py, d.y);
    PUT(pz, d.z);
    math_scale_vector(&d, &D_800DB5F4.dir, 0x7F0000);
    PUT(dx, d.x);
    PUT(dy, d.y);
    PUT(dz, d.z);
    e->kind = D_800DB5F4.kind;
    if (e->kind == 1) {
        k = math_mul_fixed(D_800DB5F4.slip, math_mul_fixed(math_reciprocal_fixed(0xA0000), 0xFF0000)) >> 16;
        if (k > 0xFF) k = 0xFF;
        e->slip = k;
    }
    car_unpack_impact(e);
}
