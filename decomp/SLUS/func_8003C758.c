/* gfx_update_particles - Moves all the particles (dust, smoke, spray) one step: gravity, wind, bouncing on the ground, fading, growing, spinning and dying. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V3;
struct Part;
typedef struct Def {
    u8 p0[0x10]; s32 grav, drag, bounce, fric, size0, size1, dsize;
    u16 spin; u8 b0, b1, db, p1[3]; s32 flags; u8 p2[0x28];
    void (*upd)(struct Part *, struct Def *, s32);
    void (*draw)(struct Part *, struct Def *, s32);
} Def;
typedef struct Part {
    Def *d; V3 vel; V3 pos; V3 next; s32 f28; s32 life; s32 ground; s32 size;
    union { s32 flags; struct { s16 ang; u8 bright, st; } b; } u; s32 f3C, f40, f44;
} Part;
extern s32 D_8004B340;
extern Part *D_8004B348;
extern V3 D_8004B354;

void gfx_update_particles(s32 arg0) {
    V3 v, w, u;
    s32 i, t, k, k2;
    Part *p;
    Def *d;

    for (i = 0, p = D_8004B348; i < D_8004B340; i++, p++) {
        if (!(p->u.flags & 0x1000000)) {
            continue;
        }
        d = p->d;
        p->life -= 0x10000;
        if (p->life <= 0) {
            p->u.flags &= ~0x1000000;
            continue;
        }
        if (d->upd != NULL) {
            d->upd(p, d, arg0);
        } else {
            if (d->drag > 0) {
                k = 0x10000 - math_mul_fixed(d->drag, 0x290);
                math_scale_vector(&w, &D_8004B354, 0x1999);
                u.x = p->vel.x - w.x;
                u.y = p->vel.y - w.y;
                u.z = p->vel.z - w.z;
                math_scale_vector(&u, &u, k);
                p->vel.x = u.x + w.x;
                p->vel.y = u.y + w.y;
                p->vel.z = u.z + w.z;
            }
            p->vel.y -= d->grav;
            v = p->vel;
            v.y -= -d->grav / 2;
            p->next.x += v.x;
            p->next.y += v.y;
            p->next.z += v.z;
            if (d->flags & 0x4000) {
                t = p->u.b.bright;
                if (d->b0 < d->b1) {
                    t += d->db;
                    if (t > d->b1) {
                        t = d->b1;
                    }
                } else if (d->b0 > d->b1) {
                    t -= d->db;
                    if (t < d->b1) {
                        t = d->b1;
                    }
                }
                p->u.b.bright = t;
                if ((d->flags & 0x400) && t == d->b1) {
                    p->u.flags &= ~0x1000000;
                    continue;
                }
            }
            if (d->flags & 0x800) {
                t = p->size;
                if (d->size0 < d->size1) {
                    t += d->dsize;
                    if (t > d->size1) {
                        t = d->size1;
                    }
                } else if (d->size0 > d->size1) {
                    t -= d->dsize;
                    if (t < d->size1) {
                        t = d->size1;
                    }
                }
                p->size = t;
            }
            if (d->flags & 0x2000) {
                p->u.b.ang += d->spin;
                if (p->u.b.ang > 0x1000) {
                    p->u.b.ang -= 0x1000;
                } else if (p->u.b.ang < 0) {
                    p->u.b.ang += 0x1000;
                }
            }
            if ((d->flags & 0x200) && p->next.y < p->ground) {
                p->u.flags &= ~0x1000000;
                continue;
            }
            if (d->flags & 0x8000) {
                k2 = 0x10000 - d->fric;
                if (p->u.flags & 0x2000000) {
                    p->next.y = p->ground;
                    p->vel.x = math_mul_fixed(p->vel.x, k2);
                    p->vel.z = math_mul_fixed(p->vel.z, k2);
                } else if (p->next.y < p->ground) {
                    p->vel.y = -math_mul_fixed(p->vel.y, d->bounce);
                    p->next.y = p->ground;
                    p->vel.x = math_mul_fixed(p->vel.x, k2);
                    p->vel.z = math_mul_fixed(p->vel.z, k2);
                    if (p->vel.y < 0x1999) {
                        p->vel.y = 0;
                        p->u.flags |= 0x2000000;
                    }
                }
            }
            p->pos = p->next;
        }
        if (d->draw != NULL) {
            d->draw(p, d, arg0);
        }
    }
}
