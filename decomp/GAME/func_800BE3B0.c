/* trk_settle_object_on_ground - Finds the ground under a flying roadside object and how far its lowest corner is from it, so the object can land and lie on the slope. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } V;
typedef struct { s32 f0; u8 *m; s32 f8, fC; V n; u8 p[0x30]; s32 h; s32 f50; s32 f54; } O;
extern V D_800E19DC[];
s32 trk_get_ground_height(V *, V *, void *, void *, s32);
s32 math_vector_length(V *);
void math_divide_vector(V *, V *, s32);
void math_scale_vector(V *, V *, s32);
void math_rotate_vector_inverse(V *, V *, void *);
void math_rotate_vector(V *, V *, void *);
s32 math_dot_product(V *, V *);
s32 math_div_fixed(s32, s32);
#define A(v,b) v.x += b->x; v.y += b->y; v.z += b->z

#define S(v,b) v.x = b.x - v.x; v.y = b.y - v.y; v.z = b.z - v.z


void trk_settle_object_on_ground(O *o, V *p) {
    V a, b, c, d, e;
    s32 f[2];
    s32 i;

    o->h = trk_get_ground_height(p, &o->n, &o->f54, f, o->h);
    math_divide_vector(&o->n, &o->n, math_vector_length(&o->n));
    math_scale_vector(&a, &o->n, 0xFFFF0000);
    math_rotate_vector_inverse(&b, &a, o->m + 0x48);
    i = b.y >= 0 ? 4 : 0;
    if (b.x < 0) i += 2;
    if (b.z < 0) i += 1;
    c = *p;
    c.y = o->h;
    math_rotate_vector(&d, &D_800E19DC[i], o->m + 0x48);
    A(d, p);
    S(d, c);
     math_div_fixed(math_dot_product(&d, &o->n), o->n.y);
}

