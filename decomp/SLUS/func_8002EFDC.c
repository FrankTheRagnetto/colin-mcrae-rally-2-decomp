/* gfx_draw_glow_reflection - Draws the reflection of a lamp on the road: a streak that starts on the ground under the lamp, fading as the lamp gets higher. (a best reading, not sure) */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 r, g, b, cd; } Col;
typedef struct { u8 pad0[0x20]; u16 w, h; } Tex;
typedef struct { Tex *tex; Col c[3]; u8 u0, v0, u1, v1, u2, v2; } Prim;
typedef struct { Vec pos; s32 unkC; u8 pad10[0xC]; u8 unk1C; } Cam;
typedef struct { u8 pad0[0x1C]; Vec pos; Vec n; u8 pad34[0x10]; s32 unk44; s32 unk48; Tex *tex; } Obj;
extern const Col D_80048854;
extern Vec D_80049DEC[];
extern Cam D_80057E88;
extern Prim D_80057EAC;
s32 math_mul_fixed(s32, s32);
void math_scale_vector(Vec *, Vec *, s32);
s32 math_dot_product(Vec *, Vec *);
void gfx_queue_world_triangle();

void gfx_draw_glow_reflection(Obj *arg0) {
    Vec q[4];
    Vec u, v;
    Col col = D_80048854;
    s32 t, d;

    q[0].x = D_80057E88.pos.x - arg0->pos.x;
    q[0].y = D_80057E88.pos.y - arg0->pos.y;
    q[0].z = D_80057E88.pos.z - arg0->pos.z;
    t = math_dot_product(&q[0], &arg0->n);
    math_scale_vector(&q[0], &arg0->n, t);
    q[0].x = D_80057E88.pos.x - q[0].x;
    q[0].y = D_80057E88.pos.y - q[0].y;
    q[0].z = D_80057E88.pos.z - q[0].z;
    math_scale_vector(&v, &D_80049DEC[0], math_mul_fixed(t, 0x20000));
    math_scale_vector(&u, &D_80049DEC[1], math_mul_fixed(D_80057E88.unkC, 0x9999));
    q[2].x = q[0].x - v.x;
    q[2].y = q[0].y - v.y;
    q[2].z = q[0].z - v.z;
    q[1].x = q[0].x + u.x;
    q[1].y = q[0].y + u.y;
    q[1].z = q[0].z + u.z;
    q[0].x -= u.x;
    q[0].y -= u.y;
    q[0].z -= u.z;
    q[3].x = q[2].x - u.x;
    q[3].y = q[2].y - u.y;
    q[3].z = q[2].z - u.z;
    q[2].x += u.x;
    q[2].y += u.y;
    q[2].z += u.z;
    d = t - 0x20000;
    if (d < 0) {
        d = 0;
    }
    d = math_mul_fixed(d, 0x20000);
    if (d > 0x10000) {
        d = 0x10000;
    }
    col.b = col.g = col.r = math_mul_fixed(math_mul_fixed(0x10000 - d, arg0->unk44), D_80057E88.unk1C << 16) >> 16;
    col.cd = 1;
    D_80057EAC.tex = arg0->tex;
    D_80057EAC.c[0] = col;
    D_80057EAC.c[1] = col;
    D_80057EAC.c[2] = col;
    D_80057EAC.u0 = 0;
    D_80057EAC.v0 = 0;
    D_80057EAC.u1 = arg0->tex->w - 1;
    D_80057EAC.v1 = 0;
    D_80057EAC.u2 = arg0->tex->w - 1;
    D_80057EAC.v2 = arg0->tex->h - 1;
    gfx_queue_world_triangle(&q[0], &q[1], &q[2], &D_80057EAC);
    D_80057EAC.v1 = arg0->tex->h - 1;
    D_80057EAC.u2 = 0;
    gfx_queue_world_triangle(&q[0], &q[2], &q[3], &D_80057EAC);
}
