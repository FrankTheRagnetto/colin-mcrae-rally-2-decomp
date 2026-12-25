/* trk_get_ground_triangle - Fetches the three corners of one ground triangle, in world position. */
typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, z, w; } Vert;
typedef struct { u8 pad[0x18]; Vert *verts; } Mesh;
typedef struct { s32 x; s32 z; Mesh *mesh; s32 pad[4]; } Obj;
typedef struct { u8 pad[0xA]; u16 obj : 11; u16 top : 5; u32 idx; } Face;
typedef struct { s32 x, y, z; } Vec;
extern Face *D_80058374;
extern Obj *D_8005837C;

s32 trk_get_ground_triangle(Vec *arg0, s16 arg1) {
    Face *f;
    Obj *o;
    Obj *base;
    Vert *verts;
    Vert *a;
    Vert *b;
    Vert *c;
    u32 idx;

    f = (Face *)((arg1 * 16) + (u32)D_80058374);
    base = D_8005837C;
    o = (Obj *)((f->obj * 0x1C) + (u32)base);
    if (o->mesh == 0) return 0;
    verts = o->mesh->verts;
    if (verts == 0) return 0;
    idx = f->idx;
    a = &verts[idx & 0x3FF];
    b = &verts[(idx >> 10) & 0x3FF];
    c = &verts[(idx >> 20) & 0x3FF];
    arg0[0].x = (a->x << 11) + o->x;
    arg0[0].y = a->y << 11;
    arg0[0].z = (a->z << 11) + o->z;
    arg0[1].x = (b->x << 11) + o->x;
    arg0[1].y = b->y << 11;
    arg0[1].z = (b->z << 11) + o->z;
    arg0[2].x = (c->x << 11) + o->x;
    arg0[2].y = c->y << 11;
    arg0[2].z = (c->z << 11) + o->z;
    return 1;
}
