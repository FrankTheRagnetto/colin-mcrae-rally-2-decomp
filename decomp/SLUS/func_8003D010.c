/* gfx_spawn_particle - Creates one particle of a chosen kind at a place, with a speed, random scatter, size and colour; when all places are taken it replaces the oldest one. */
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 r, g, b; } Rgb;
typedef struct Part Part;
typedef struct Kind Kind;
struct Kind {
    s32 *unk0; s32 unk4, unk8, unkC; u8 pad10[0x10]; s32 unk20, unk24; u8 pad28[6]; u8 unk2E; u8 pad2F[2]; Rgb unk31; s32 flags; s32 unk38;
    u8 pad3C[0x2C]; void (*unk68)(Part *, Kind *, s32); s32 unk6C;
};
struct Part {
    Kind *kind; Vec dir; Vec pos; Vec org; s32 unk28; s32 *unk2C; s32 unk30, unk34; union { u32 flags; struct { s16 unk38; u8 unk3A, unk3B; } s; } u; Rgb unk3C; s32 unk40, unk44;
};
extern s32 D_8004B33C;
extern s32 D_8004B340;
extern Kind *D_8004B344;
extern Part *D_8004B348;
extern s32 D_8004B350;
s32 math_mul_fixed(s32, s32);
void math_cross_product(Vec *, Vec *, Vec *);
void math_scale_vector(Vec *, Vec *, s32);
void math_divide_vector(Vec *, Vec *, s32);
s32 math_dot_product(Vec *, Vec *);
s32 math_vector_length(Vec *);
s32 rand(void);
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define RND() ((rand() & 0x7FFF) * 2)

void gfx_spawn_particle(s32 arg0, Vec *arg1, Vec *arg2, s32 arg3, s32 arg4, Rgb *arg5, u8 arg6, s32 arg7) {
    Vec a, b, c;
    Kind *k = NULL;
    Part *p, *q;
    s32 r0, r1, r2;
    s32 i, max, age;
    u8 basis;

    if (arg0 >= 0 && arg0 < D_8004B33C) {
        k = &D_8004B344[arg0];
    }
    if (!(k->flags & 0x100)) {
        return;
    }
    basis = 0;
    if ((k->flags & 0x10000) && ABS(arg2->x) > 0xA0 && ABS(arg2->z) > 0xA0) {
        s32 dot;

        math_divide_vector(&a, arg2, math_vector_length(arg2));
        if (a.y > 0x8000) {
            b.x = a.x;
            b.y = 0;
            b.z = a.z;
            math_divide_vector(&b, &b, math_vector_length(&b));
        } else {
            b.x = 0;
            b.y = 0x10000;
            b.z = 0;
        }
        dot = math_dot_product(&a, &b);
        b.x -= math_mul_fixed(a.x, dot);
        b.y -= math_mul_fixed(a.y, dot);
        b.z -= math_mul_fixed(a.z, dot);
        math_divide_vector(&b, &b, math_vector_length(&b));
        math_cross_product(&c, &a, &b);
        math_divide_vector(&c, &c, math_vector_length(&c));
        basis = 1;
    }
    max = 0;
    i = 0;
    arg0 = D_8004B350;
    q = &D_8004B348[arg0];
    do { p = NULL; } while (0);
    for (; i < D_8004B340; D_8004B350++, q++) {
        if (D_8004B350 >= D_8004B340) {
            q = D_8004B348;
            D_8004B350 = 0;
        }
        if (!(q->u.flags & 0x1000000)) {
            p = q;
            break;
        }
        age = *(s32 *)q->kind - (s32)q->unk2C;
        if (age > max) {
            arg0 = D_8004B350;
            max = age;
        }
        i++;
    }
    if (p == NULL) {
        p = &D_8004B348[arg0];
    }
    r0 = RND() - 0x8000;
    r1 = RND() - 0x8000;
    r2 = RND() - 0x8000;
    p->dir.x = arg2->x;
    p->dir.y = arg2->y;
    p->dir.z = arg2->z;
    p->org.x = arg1->x;
    p->org.y = arg1->y;
    p->org.z = arg1->z;
    p->pos = p->org;
    p->unk30 = arg3;
    p->unk28 = arg4;
    if (k->flags & 0x10000) {
        if (basis) {
            if (k->unk4 != 0) {
                math_scale_vector(&c, &c, math_mul_fixed(r0, k->unk4));
                p->dir.x += c.x;
                p->dir.y += c.y;
                p->dir.z += c.z;
            }
            if (k->unk8 != 0) {
                math_scale_vector(&b, &b, math_mul_fixed(r1, k->unk8));
                p->dir.x += b.x;
                p->dir.y += b.y;
                p->dir.z += b.z;
            }
            if (k->unkC != 0) {
                math_scale_vector(&a, &a, math_mul_fixed(r2, k->unkC));
                p->dir.x += a.x;
                p->dir.y += a.y;
                p->dir.z += a.z;
            }
        } else {
            p->dir.x += math_mul_fixed(r0, k->unk4);
            p->dir.y += math_mul_fixed(r2, k->unkC);
            p->dir.z += math_mul_fixed(r2, k->unk8);
        }
    } else {
        p->dir.x += math_mul_fixed(r0, k->unk4);
        p->dir.y += math_mul_fixed(r1, k->unk8);
        p->dir.z += math_mul_fixed(r2, k->unkC);
    }
    p->kind = k;
    p->unk2C = k->unk0;
    p->u.s.unk3A = k->unk2E;
    if (k->flags & 0x1000) {
        p->unk34 = k->unk20 + math_mul_fixed(k->unk24, RND());
    } else {
        p->unk34 = k->unk20;
    }
    if (arg5 != NULL) {
        p->unk3C.r = arg5->r;
        p->unk3C.g = arg5->g;
        p->unk3C.b = arg5->b;
    } else {
        p->unk3C.r = k->unk31.r;
        p->unk3C.g = k->unk31.g;
        p->unk3C.b = k->unk31.b;
    }
    if (k->flags & 0x20000) {
        p->unk3C.r = p->unk3C.r * arg6 >> 8;
        p->unk3C.g = p->unk3C.g * arg6 >> 8;
        p->unk3C.b = p->unk3C.b * arg6 >> 8;
    }
    p->unk40 = k->unk38;
    p->u.flags |= 0x1000000;
    p->u.flags &= ~0x2000000;
    p->u.s.unk38 = 0;
    if (k->unk68 != NULL) {
        k->unk68(p, k, arg7);
    }
}
