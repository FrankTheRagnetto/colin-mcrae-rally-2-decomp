/* car_move_shown_body_point - Moves one point of the shown car's bodywork when it is dented, never further than that point is allowed to go. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { s16 x, y, z, w; s32 f8; s8 mx, my, mz, mw; } Lim;
typedef struct { s16 x, y, z, w; s32 f8; } Vert;
typedef struct { s32 f0, f4; Vert *v; } Mesh;
typedef struct { Mesh *mesh[30]; Lim *lim[30]; } Body;

void car_move_shown_body_point(V3 *p, s32 a, s32 b, Body *body) {
    V3 d, base, v;

    base.x = body->lim[a][b].x << 11;
    base.y = body->lim[a][b].y << 11;
    base.z = body->lim[a][b].z << 11;
    d.x = p->x - base.x;
    d.y = p->y - base.y;
    d.z = p->z - base.z;
    v.x = d.x >> 6;
    v.y = d.y >> 6;
    v.z = d.z >> 6;
#define STOP(c, m) if ((v.c > 0 && body->lim[a][b].m <= 0) || (v.c < 0 && body->lim[a][b].m >= 0)) v.c = 0;
    STOP(x, mx)
    STOP(y, my)
    STOP(z, mz)
#define CLAMP(c, m) if ((v.c > body->lim[a][b].m && v.c > 0) || (v.c < body->lim[a][b].m && v.c < 0)) v.c = body->lim[a][b].m;
    CLAMP(x, mx)
    CLAMP(y, my)
    CLAMP(z, mz)
    d.x = v.x << 6;
    d.y = v.y << 6;
    d.z = v.z << 6;
    p->x = base.x + d.x;
    p->y = base.y + d.y;
    p->z = base.z + d.z;
    body->mesh[a]->v[b].x = p->x / 2048;
    body->mesh[a]->v[b].y = p->y / 2048;
    body->mesh[a]->v[b].z = p->z / 2048;
}
