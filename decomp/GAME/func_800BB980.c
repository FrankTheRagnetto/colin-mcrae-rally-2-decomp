/* gfx_draw_car_shadow - Draws one car's shadow as a flat picture on the ground, plus a small dark patch under each wheel that fades as the wheel lifts. Arcade races with rivals use a simpler shadow. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { Vec r[3]; } Mat;
typedef struct { s32 m[3][3]; Vec t; } Frame;
#define SET(v, a, b, c) ((v)->x = (a), (v)->y = (b), (v)->z = (c))
typedef struct { u8 p[0x48]; s32 f48; } Obj;
typedef struct {
    u8 p0[0x448];
    Vec v448;
    u8 p454[0x284];
    Obj *f6D8;
    u8 p6DC[0x3DE];
    s8 fABA;
} Car;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { u8 p[0x20]; s16 w, h; } Tex;
typedef struct { u8 u, v; } UV;
typedef struct { Tex *tex; Col c[3]; UV uv[3]; } Prim;
typedef struct { Vec quad[4][4]; Vec c[4]; s32 fF0; s32 fF4[4]; u8 p104[3]; u8 f107; } Skid;
extern Col D_8005B988;
extern Skid *D_800D729C;
extern Tex *D_800D72A4;
extern Tex *D_800D72A8;
extern Obj *D_800DAD94[];
s32 math_mul_fixed(s32, s32);
void math_scale_vector(Vec *, Vec *, s32);
s32 math_dot_product(Vec *, Vec *);
s32 race_has_rival_cars(void);
void math_get_matrix_position(Vec *, s32 *);
void gfx_queue_world_triangle(Vec *, Vec *, Vec *, Prim *);
void gfx_set_triangle_depth_offset(s32);

void gfx_draw_car_shadow(Car *arg0, s32 arg1) {
    Col col = D_8005B988;
    Vec a;
    Vec b;
    Prim prim;
    s32 hw, hh, w, h, i;
    Skid *s = &D_800D729C[arg0->fABA];

    if (!(u8)race_has_rival_cars()) {
        math_get_matrix_position(&b, &D_800DAD94[arg1]->f48);
        math_get_matrix_position(&a, &arg0->f6D8->f48);
        b.x -= a.x;
        b.y -= a.y;
        b.z -= a.z;
        gfx_set_triangle_depth_offset(math_dot_product(&b, &arg0->v448) < 0 ? 0x60 : 0x20);
        prim.c[0] = col;
        prim.c[1] = col;
        prim.c[2] = col;
        if (D_800D72A4) {
            prim.tex = D_800D72A4;
            hw = D_800D72A4->w / 2;
            hh = D_800D72A4->h / 2;
            w = D_800D72A4->w - 1;
            h = D_800D72A4->h - 1;
        } else {
            prim.tex = 0;
            h = w = hh = hw = 0;
        }
        b.x = s->c[3].x - s->c[1].x;
        b.y = s->c[3].y - s->c[1].y;
        b.z = s->c[3].z - s->c[1].z;
        math_scale_vector(&b, &b, 0x8000);
        b.x = s->c[1].x + b.x;
        b.y = s->c[1].y + b.y;
        b.z = s->c[1].z + b.z;
        a.x = s->c[2].x - s->c[0].x;
        a.y = s->c[2].y - s->c[0].y;
        a.z = s->c[2].z - s->c[0].z;
        math_scale_vector(&a, &a, 0x8000);
        a.x = s->c[0].x + a.x;
        a.y = s->c[0].y + a.y;
        a.z = s->c[0].z + a.z;
        b.x -= a.x;
        b.y -= a.y;
        b.z -= a.z;
        math_scale_vector(&b, &b, 0x8000);
        a.x += b.x;
        a.y += b.y;
        a.z += b.z;
        prim.uv[1].u = hw;
        prim.uv[1].v = hh;
        prim.uv[0].u = 0;
        prim.uv[0].v = 0;
        prim.uv[2].u = 0;
        prim.uv[2].v = h;
        gfx_queue_world_triangle(&s->c[0], &a, &s->c[3], &prim);
        prim.uv[0].u = w;
        prim.uv[0].v = 0;
        prim.uv[2].u = 0;
        prim.uv[2].v = 0;
        gfx_queue_world_triangle(&s->c[1], &a, &s->c[0], &prim);
        prim.uv[0].u = w;
        prim.uv[0].v = h;
        prim.uv[2].u = w;
        prim.uv[2].v = 0;
        gfx_queue_world_triangle(&s->c[2], &a, &s->c[1], &prim);
        prim.uv[0].u = 0;
        prim.uv[0].v = h;
        prim.uv[2].u = w;
        prim.uv[2].v = h;
        gfx_queue_world_triangle(&s->c[3], &a, &s->c[2], &prim);
        if (s->f107) {
            if (D_800D72A4) {
                prim.tex = D_800D72A8;
                w = D_800D72A8->w - 1;
                h = D_800D72A8->h - 1;
            }
            prim.uv[0].u = 0;
            prim.uv[1].v = 0;
            for (i = 0; i < 4; i++) {
                if (s->fF4[i]) {
                    prim.c[0].b = prim.c[0].g = prim.c[0].r = math_mul_fixed(col.r << 16, s->fF4[i]) >> 16;
                    prim.c[1] = prim.c[0];
                    prim.c[2] = prim.c[0];
                    prim.uv[0].v = 0;
                    prim.uv[1].u = w;
                    prim.uv[2].u = 0;
                    prim.uv[2].v = h;
                    gfx_queue_world_triangle(&s->quad[i][0], &s->quad[i][1], &s->quad[i][3], &prim);
                    prim.uv[0].v = h;
                    prim.uv[1].u = w;
                    prim.uv[2].u = w;
                    prim.uv[2].v = h;
                    gfx_queue_world_triangle(&s->quad[i][3], &s->quad[i][1], &s->quad[i][2], &prim);
                }
            }
        }
    } else {
        gfx_set_triangle_depth_offset(0x28);
        prim.c[0] = col;
        prim.c[1] = col;
        prim.c[2] = col;
        if (D_800D72A4) {
            prim.tex = D_800D72A4;
            w = D_800D72A4->w - 1;
            h = D_800D72A4->h - 1;
        }
        prim.uv[0].u = 0;
        prim.uv[0].v = 0;
        prim.uv[1].u = w;
        prim.uv[1].v = 0;
        prim.uv[2].u = w;
        prim.uv[2].v = h;
        gfx_queue_world_triangle(&s->c[3], &s->c[0], &s->c[1], &prim);
        gfx_queue_world_triangle(&s->c[1], &s->c[2], &s->c[3], &prim);
    }
}
