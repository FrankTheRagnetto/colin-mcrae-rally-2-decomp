/* trk_find_visible_squares - Finds which track squares the camera can see, walking outwards in a spiral from the camera's own square and stopping when enough are found, then adds the square the camera belongs to. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 x, z; } P2;
typedef struct { s32 k, h; } Info;
typedef struct { s32 x, z; Info *info; s32 pad[4]; } Cell;
typedef struct View { u8 pad0[0xC]; struct View *next; u8 pad10[0x70]; s32 dx; u8 pad84[0x14]; s32 dz; V3 pos; u8 padA8[4]; s16 id; } View;
extern u32 D_80049E98, D_80049E9C, D_80049EAC;
extern Cell *D_8005837C;
extern u16 D_80058380[];
extern P2 D_800583C0;
extern u32 D_800583D0[];
extern s32 D_800584D0, D_800584D4, D_800584DC;
s32 math_vector_length(V3 *);
void math_divide_vector(V3 *, V3 *, s32);
s32 math_mul_fixed(s32, s32);
void gfx_swap_view_position(s32, s32, s32);
void gfx_restore_view_position(void);
void trk_get_column_and_row(V3 *, s32 *);
u8 gfx_is_sphere_in_view(s32, s32, s32, s32);
void trk_add_visible_square(s16);

void trk_find_visible_squares(View *v) {
    V3 d, e, p;
    s32 g[2];
    s32 cx, cz, dist;
    s16 n, step, count;
    u32 dir;
    s32 idx, h, x, z;
    u32 i;
    Cell *c;

    n = D_80049EAC;
    dir = 0;
    d.x = v->dx;
    d.y = 0;
    d.z = v->dz;
    D_80049E9C = 0;
    math_divide_vector(&d, &d, math_vector_length(&d));
    count = 0;
    D_80049E9C = 0;
    e.x = v->pos.x - (d.x << 7);
    e.z = v->pos.z - (d.z << 7);
    step = 1;
    dist = math_mul_fixed(d.x, e.x) + math_mul_fixed(d.z, e.z);
    cx = (v->pos.x - D_800583C0.x) / 64;
    cz = (D_800583C0.z - v->pos.z) / 64;
    p.x = v->pos.x;
    p.y = v->pos.y;
    p.z = v->pos.z;
    gfx_swap_view_position(0, 0, 0);
    trk_get_column_and_row(&p, g);
    for (i = 0; i < D_80049E98 && D_80049E9C < D_80049EAC && n > 0; i++) {
        if (g[0] >= 0 && g[0] < D_800584DC && g[1] >= 0 && g[1] < D_800584D4) {
            idx = g[1] * D_800584DC + g[0];
            c = &D_8005837C[idx];
            if (dist < math_mul_fixed(d.x, c->x) + math_mul_fixed(d.z, c->z)) {
                if (c->info != 0) h = c->info->h;
                else h = D_800584D0;
                if (gfx_is_sphere_in_view(c->x - v->pos.x, -v->pos.y, c->z - v->pos.z, h)) {
                    x = (c->x - D_800583C0.x) / 64;
                    z = (D_800583C0.z - c->z) / 64;
                    x -= cx;
                    math_mul_fixed(x, x);
                    z -= cz;
                    math_mul_fixed(z, z);
                    n = step * 5 + 4;
                    D_80058380[D_80049E9C++] = idx;
                    D_800583D0[idx >> 5] |= 1 << (idx & 0x1F);
                } else {
                    n--;
                }
            }
        }
        switch (dir) {
        case 0: g[1]--; break;
        case 1: g[0]++; break;
        case 2: g[1]++; break;
        case 3: g[0]--; break;
        }
        count++;
        if (count == step) {
            switch (dir) {
            case 0: dir = 1; break;
            case 1: dir = 2; step++; break;
            case 2: dir = 3; break;
            case 3: dir = 0; step++; break;
            }
            count = 0;
        }
    }
    gfx_restore_view_position();
    do {
        trk_add_visible_square(v->id);
        v = v->next;
    } while (v != 0);
}
