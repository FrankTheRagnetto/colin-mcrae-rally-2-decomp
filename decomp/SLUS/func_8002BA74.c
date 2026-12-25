/* gfx_draw_model_tree - Draws a model and everything attached to it (body, wheels, parts), skipping what is hidden in this view or outside the picture, each at its own brightness. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 m[9]; s32 x, y, z; } M;
typedef struct { s32 u0, n, u8_; u8 fl, b; u8 p[2]; } L;
typedef struct { s32 u0, u4, u8_; u8 p[0x18 - 0xC]; L lod[3]; u8 cur; u8 q; s16 u4A; } D;
typedef struct O { s32 u0; struct O *next, *child, *up; D *d; u8 p0[0x78 - 0x14]; M m; u8 p1[0xB4 - 0xA8]; u8 kind, p2[2], b7, b8, p3; u16 flags; } O;
extern void (*D_80049C80)(O *, s32, s32, s32);
extern u8 D_80049C8C;
extern O *D_80049CF0;
extern u8 D_80049D34;
extern M D_8004B2F0;
extern M D_80056B80;
void math_scale_transform(M *, M *, s32);
void math_combine_transforms(M *, M *, M *);
void gfx_load_object_transform(M *);
void gfx_load_lights_for_object(M *, M *);
u8 gfx_is_sphere_in_view(s32, s32, s32, s32);
void gfx_draw_unlit_object(L *, s32, s32, u8);
void gfx_draw_lit_object(L *, s32, s32);

O *gfx_draw_model_tree(O *arg0, M *arg1, M *arg2, s32 arg3) {
    M m;
    O *o = arg0;
    D *d;
    L *l;

    if (o != NULL) {
        D_80049D34 = o->b7;
        math_scale_transform(&D_80056B80, &D_8004B2F0, (D_80049D34 + 1) << 8);
        if (o->b8 & D_80049C8C) {
            o = o->child;
            while (o != NULL) {
                gfx_draw_model_tree(o, arg1, arg2, arg3);
                o = o->next;
            }
            o = arg0;
            if (o->kind == 0) {
                d = o->d;
                if (d != NULL && d->lod[d->cur].n != 0) {
                    if (!(o->flags & 2) || o->up != D_80049CF0) {
                        math_combine_transforms(&m, &o->m, arg2);
                        math_combine_transforms(&m, &m, arg1);
                        gfx_load_object_transform(&m);
                        D_80049CF0 = o;
                    }
                    if (gfx_is_sphere_in_view(0, 0, 0, d->u8_)) {
                        l = &d->lod[d->cur];
                        if (D_80049C80 != NULL) {
                            D_80049C80(o, m.x, m.y, m.z);
                        }
                        if (l->fl & 0x20) {
                            gfx_draw_unlit_object(l, arg3 + d->u4A, d->u4, l->b);
                        } else {
                            gfx_load_lights_for_object(&D_80056B80, &o->m);
                            gfx_draw_lit_object(l, arg3 + d->u4A, d->u4);
                        }
                    }
                }
            }
        }
    }
    return o;
}
