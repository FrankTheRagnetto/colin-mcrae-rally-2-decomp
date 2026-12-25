/* gfx_draw_particles - Draws every live particle (smoke, dust, snow, flames): picks its picture or animation frame, size, angle, colour and place, and hands it on as a flat picture; special kinds draw themselves. */
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 r, g, b, cd; } Col;
typedef struct Part Part;
typedef struct Kind Kind;
typedef struct { u8 pad0[0x24]; Vec pos; } Node;
struct Kind {
    s32 unk0; u8 pad4[0x30]; union { s32 flags; struct { u32 lo : 17, b17 : 1, hi : 14; } b; } u; s32 unk38; s32 unk3C, unk40, unk44, unk48; s32 *unk4C; s32 unk50, unk54, unk58;
    void (*unk5C)(Part *, Kind *, s32); u8 pad60[0x10];
};
struct Part {
    Kind *kind; Vec dir; Vec pos; Vec org; Node *unk28; s32 unk2C; s32 unk30, unk34;
    union { u32 flags; struct { s16 unk38; u8 unk3A, unk3B; } s; } u; u8 r, g, b, unk3F; s32 unk40, unk44;
};
typedef struct { Vec pos; s32 unkC, unk10, unk14, unk18; Col c; union { u32 flags; s16 ang; struct { u32 lo : 16, b16 : 1, b17 : 1, hi : 14; } b; } u; } Spr;
extern s32 D_8004B340;
extern Part *D_8004B348;
s32 math_mul_fixed(s32, s32);
void gfx_queue_sprite(Spr *, s32);

void gfx_draw_particles(s32 arg0) {
    Spr s;
    Spr *ps = &s;
    Col *c;
    Part *p;
    Kind *k;
    s32 i, f, t, tex, scale;

    ps->u.b.b16 = 0;
    c = &s.c;
    for (i = 0, p = D_8004B348; i < D_8004B340; i++, p++) {
        if (!(p->u.flags & 0x1000000)) {
            continue;
        }
        k = p->kind;
        if (k->unk5C != 0) {
            k->unk5C(p, k, arg0);
            continue;
        }
        if (k->unk4C != 0) {
            t = k->unk0 - p->unk2C;
            f = 0;
            if (t > k->unk54 && k->unk58 > 0) {
                f = (t - k->unk54) / k->unk58;
                if (k->u.flags & 0x80000) {
                    f += ((u32)p & 0xFFFF) % k->unk50;
                }
                if (f >= k->unk50 && !(k->u.flags & 0x40000)) {
                    f = k->unk50 - 1;
                } else {
                    f = f % k->unk50;
                }
            }
            tex = k->unk4C[f];
        } else {
            tex = p->unk40;
        }
        if (tex == 0) {
            continue;
        }
        scale = p->unk34;
        if (scale == 0x10000) {
            ps->unkC = k->unk3C;
            ps->unk10 = k->unk40;
            ps->unk14 = k->unk44;
            ps->unk18 = k->unk48;
        } else {
            ps->unkC = math_mul_fixed(k->unk3C, scale);
            ps->unk10 = math_mul_fixed(k->unk40, scale);
            ps->unk14 = math_mul_fixed(k->unk44, scale);
            ps->unk18 = math_mul_fixed(k->unk48, scale);
        }
        if (k->u.flags & 0x2000) {
            ps->u.ang = p->u.s.unk38;
        } else {
            ps->u.ang = 0;
        }
        ps->pos = p->pos;
        if (p->unk28 != 0) {
            ps->pos.x += p->unk28->pos.x;
            ps->pos.y += p->unk28->pos.y;
            ps->pos.z += p->unk28->pos.z;
        }
        ps->u.b.b17 = k->u.b.b17;
        if (p->u.s.unk3A == 0xFF) {
            c->r = p->r;
            c->g = p->g;
            c->b = p->b;
            c->cd = 0xFF;
        } else if (s.u.flags & 0x20000) {
            c->r = p->r;
            c->g = p->g;
            c->b = p->b;
            c->cd = 0x80;
        } else {
            c->r = p->u.s.unk3A;
            c->g = p->u.s.unk3A;
            c->b = p->u.s.unk3A;
            c->cd = p->u.s.unk3A;
        }
        gfx_queue_sprite(&s, tex);
    }
}
