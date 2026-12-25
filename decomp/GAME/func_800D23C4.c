/* gfx_draw_precipitation - Draws the falling rain as thin slanted streaks and the snow as swaying flakes, each repeated four times around the view; at night the flakes get darker with distance. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { s32 x, y; } V2;
typedef struct { s16 x, y, z, w; } SV;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { void *tex; Col c[3]; u8 uv[6]; } Mat;
typedef struct { V pos; V2 b[2]; Col c; } Win;
typedef struct {
    s32 x0, x4; V pos, old, up; V vel; V x38; u8 pad44[0x10];
    s32 x54, x58, x5C, x60, x64, x68, x6C, x70; s16 n, first; u8 x78; u8 pad79[3];
} Snow;
typedef struct { V p; s32 xC, x10, x14, x18; u8 x1C, x1D; u8 pad1E[2]; } Flake;
extern s16 D_80013140[];
extern u8 *D_800DAD94[];
extern V D_800E3BB4;
extern V D_800E3BC4;
extern V D_800E3BD4;
extern V D_800E3BE4;
extern V2 D_800E3BF4[4];
extern V2 D_800E3C14;
extern V D_800E3C24;
extern V *D_800E3C34[3];
extern SV D_800E3C44[3];
extern SV D_800E3C64[4];
extern SV D_800E3C84[3];
extern SV *D_800E3CA4[3];
extern s32 D_800E3D34;
extern Mat D_800E3D3C;
extern Flake D_800E3D54[];
extern V D_800E41DC[3];
extern s32 D_800E4218[];
extern Snow *D_800E422C;
extern Win D_800E4260;
s32 math_mul_fixed(s32, s32);
void math_divide_vector(V *, V *, s32);
u8 track_is_night(void);
void gfx_queue_sprite(Win *, s32);
void math_get_matrix_z_axis(V *, void *);
void gfx_queue_world_triangle_packed(SV *, SV *, SV *, Mat *);
void gfx_set_triangle_depth_offset(s32);
void gfx_queue_triangle_like_last(SV *, SV *, SV *);
s32 func_8003E284(s32);
s32 cam_get_view_kind(u8);

static inline void scale(V *v, s32 k) {
    v->x = math_mul_fixed(v->x, k);
    v->y = math_mul_fixed(v->y, k);
    v->z = math_mul_fixed(v->z, k);
}

#define FOG() \
    if (track_is_night()) { \
        s32 d; \
        D_800E3BC4.x = D_800E4260.pos.x - s->pos.x; \
        D_800E3BC4.y = D_800E4260.pos.y - s->pos.y; \
        D_800E3BC4.z = D_800E4260.pos.z - s->pos.z; \
        d = math_mul_fixed(math_mul_fixed(D_800E3BC4.x, D_800E3BC4.x) + math_mul_fixed(D_800E3BC4.y, D_800E3BC4.y) + math_mul_fixed(D_800E3BC4.z, D_800E3BC4.z), 0x395); \
        if (d > 0x10000) d = 0x10000; \
        D_800E4260.c.r = D_800E4260.c.g = D_800E4260.c.b = math_mul_fixed(0x10000 - d, 0x640000) >> 16; \
    }

void gfx_draw_precipitation(s32 arg0, s32 arg1) {
    s32 k, n, i, j, m, t;
    Snow *s;
    Flake *f;

    s = &D_800E422C[arg0];
    D_800E3CA4[0] = &D_800E3C44[0];
    D_800E3CA4[1] = &D_800E3C44[1];
    D_800E3CA4[2] = &D_800E3C44[2];
    if (cam_get_view_kind(arg1) == 3 && s->x0 == 1) gfx_set_triangle_depth_offset(0x20);
    else gfx_set_triangle_depth_offset(0);
    k = 0x10000;
    D_800E3C24 = s->pos;
    n = s->x58 >> 16;
    if (cam_get_view_kind(arg1) == 3 && s->x0 == 2) {
        math_get_matrix_z_axis(&D_800E3BC4, D_800DAD94[arg1] + 0x48);
        scale(&D_800E3BC4, 0x1E0000);
        s->pos.x += D_800E3BC4.x;
        s->pos.y += D_800E3BC4.y;
        s->pos.z += D_800E3BC4.z;
        k = 0x30000;
    }
    (D_800E4260.b + 0)->x = -math_mul_fixed(k, 0x2666);
    (D_800E4260.b + 0)->y = math_mul_fixed(k, 0x2666);
    (D_800E4260.b + 1)->x = math_mul_fixed(k, 0x2666);
    (D_800E4260.b + 1)->y = -math_mul_fixed(k, 0x2666);
    (D_800E3BF4 + 0)->x = s->pos.x - math_mul_fixed(k, 0x60000);
    (D_800E3BF4 + 0)->y = s->pos.z - math_mul_fixed(k, 0x60000);
    (D_800E3BF4 + 1)->x = s->pos.x;
    (D_800E3BF4 + 1)->y = s->pos.z - math_mul_fixed(k, 0x60000);
    (D_800E3BF4 + 2)->x = s->pos.x - math_mul_fixed(k, 0x60000);
    (D_800E3BF4 + 2)->y = s->pos.z;
    (D_800E3BF4 + 3)->x = s->pos.x;
    (D_800E3BF4 + 3)->y = s->pos.z;
    D_800E3C64[0].x = D_800E3BF4[0].x >> 11;
    D_800E3C64[0].z = D_800E3BF4[0].y >> 11;
    D_800E3C64[1].x = D_800E3BF4[1].x >> 11;
    D_800E3C64[1].z = D_800E3BF4[1].y >> 11;
    D_800E3C64[2].x = D_800E3BF4[2].x >> 11;
    D_800E3C64[2].z = D_800E3BF4[2].y >> 11;
    D_800E3C64[3].x = D_800E3BF4[3].x >> 11;
    D_800E3C64[3].z = D_800E3BF4[3].y >> 11;
    if (s->x0 == 1) {
        if (s->x64 == 0x10000) {
            D_800E3D3C.c[0].r = 0x14;
            D_800E3D3C.c[0].g = 0x14;
            D_800E3D3C.c[0].b = 0x14;
        } else if (s->x64 == 0) {
            D_800E3D3C.c[0].r = 0;
            D_800E3D3C.c[0].g = 0;
            D_800E3D3C.c[0].b = 0;
        } else {
            D_800E3D3C.c[0].r = math_mul_fixed(0x140000, s->x64) >> 16;
            D_800E3D3C.c[0].g = math_mul_fixed(0x140000, s->x64) >> 16;
            D_800E3D3C.c[0].b = math_mul_fixed(0x140000, s->x64) >> 16;
        }
        D_800E3D3C.c[1] = D_800E3D3C.c[2] = D_800E3D3C.c[0];
        D_800E3C34[0] = &D_800E41DC[0];
        D_800E3C34[1] = &D_800E41DC[1];
        D_800E3C34[2] = &D_800E41DC[2];
        math_get_matrix_z_axis(&D_800E3BC4, D_800DAD94[arg1] + 0x48);
        D_800E3BD4.x = math_mul_fixed(D_800E3BC4.y, s->up.z) - math_mul_fixed(D_800E3BC4.z, s->up.y);
        D_800E3BD4.y = math_mul_fixed(D_800E3BC4.z, s->up.x) - math_mul_fixed(D_800E3BC4.x, s->up.z);
        D_800E3BD4.z = math_mul_fixed(D_800E3BC4.x, s->up.y) - math_mul_fixed(D_800E3BC4.y, s->up.x);
        math_divide_vector(&D_800E3BD4, &D_800E3BD4, func_8003E284(math_mul_fixed(D_800E3BD4.x, D_800E3BD4.x) + math_mul_fixed(D_800E3BD4.y, D_800E3BD4.y) + math_mul_fixed(D_800E3BD4.z, D_800E3BD4.z)) << 2);
        t = math_mul_fixed(s->x58, D_800E3D34);
        if (t > 0x10000) t = 0x10000;
        t = math_mul_fixed(0xCCCD, t) + 0x13333;
        D_800E3BD4.x = math_mul_fixed(D_800E3BD4.x, math_mul_fixed(0xCCC, t));
        D_800E3BD4.y = math_mul_fixed(D_800E3BD4.y, math_mul_fixed(0xCCC, t));
        D_800E3BD4.z = math_mul_fixed(D_800E3BD4.z, math_mul_fixed(0xCCC, t));
        D_800E3BE4.x = math_mul_fixed(s->up.x, 0x20000);
        D_800E3BE4.y = math_mul_fixed(s->up.y, 0x20000);
        D_800E3BE4.z = math_mul_fixed(s->up.z, 0x20000);
        for (i = 0; i < n; i++) {
            f = &D_800E3D54[s->first + i];
            *D_800E3C34[1] = f->p;
            D_800E3C34[0]->x = D_800E3C34[1]->x - D_800E3BE4.x;
            D_800E3C34[0]->y = D_800E3C34[1]->y - D_800E3BE4.y;
            D_800E3C34[0]->z = D_800E3C34[1]->z - D_800E3BE4.z;
            D_800E3C34[2]->x = D_800E3C34[1]->x + D_800E3BD4.x;
            D_800E3C34[2]->y = D_800E3C34[1]->y + D_800E3BD4.y;
            D_800E3C34[2]->z = D_800E3C34[1]->z + D_800E3BD4.z;
            D_800E3C34[1]->x -= D_800E3BD4.x;
            D_800E3C34[1]->y -= D_800E3BD4.y;
            D_800E3C34[1]->z -= D_800E3BD4.z;
            D_800E3C44[0].x = D_800E3C34[0]->x >> 11;
            D_800E3C44[0].y = D_800E3C34[0]->y >> 11;
            D_800E3C44[0].z = D_800E3C34[0]->z >> 11;
            D_800E3C44[1].x = D_800E3C34[1]->x >> 11;
            D_800E3C44[1].y = D_800E3C34[1]->y >> 11;
            D_800E3C44[1].z = D_800E3C34[1]->z >> 11;
            D_800E3C44[2].x = D_800E3C34[2]->x >> 11;
            D_800E3C44[2].y = D_800E3C34[2]->y >> 11;
            D_800E3C44[2].z = D_800E3C34[2]->z >> 11;
            if (i == 0) {
                gfx_queue_world_triangle_packed(D_800E3CA4[0], D_800E3CA4[1], D_800E3CA4[2], &D_800E3D3C);
            } else {
                gfx_queue_triangle_like_last(D_800E3CA4[0], D_800E3CA4[1], D_800E3CA4[2]);
            }
            D_800E3C84[0].x = D_800E3C44[0].x - D_800E3C64[0].x;
            D_800E3C84[0].z = D_800E3C44[0].z - D_800E3C64[0].z;
            D_800E3C84[1].x = D_800E3C44[1].x - D_800E3C64[0].x;
            D_800E3C84[1].z = D_800E3C44[1].z - D_800E3C64[0].z;
            D_800E3C84[2].x = D_800E3C44[2].x - D_800E3C64[0].x;
            D_800E3C84[2].z = D_800E3C44[2].z - D_800E3C64[0].z;
            for (j = 1; j < 4; j++) {
                for (m = 0; m < 3; m++) {
                    D_800E3C44[m].x = D_800E3C84[m].x + D_800E3C64[j].x;
                    D_800E3C44[m].z = D_800E3C84[m].z + D_800E3C64[j].z;
                }
                gfx_queue_triangle_like_last(D_800E3CA4[0], D_800E3CA4[1], D_800E3CA4[2]);
            }
        }
    } else {
        for (i = 0; i < n; i++) {
            f = &D_800E3D54[s->first + i];
            D_800E4260.pos = f->p;
            if (cam_get_view_kind(arg1) == 3) {
                D_800E3BC4.x = f->p.x - D_800E3C24.x;
                D_800E3BC4.y = f->p.y - D_800E3C24.y;
                D_800E3BC4.z = f->p.z - D_800E3C24.z;
                scale(&D_800E3BC4, k);
                D_800E4260.pos.x = D_800E3BC4.x + s->pos.x;
                D_800E4260.pos.y = D_800E3BC4.y + s->pos.y;
                D_800E4260.pos.z = D_800E3BC4.z + s->pos.z;
            }
            t = math_mul_fixed(D_80013140[(f->x14 / 360 >> 4) & 0xFFF] * 4, f->x10);
            D_800E3BB4.x = math_mul_fixed(s->x38.x, t);
            D_800E3BB4.y = math_mul_fixed(s->x38.y, t);
            D_800E3BB4.z = math_mul_fixed(s->x38.z, t);
            D_800E4260.pos.x += D_800E3BB4.x;
            D_800E4260.pos.y += D_800E3BB4.y;
            D_800E4260.pos.z += D_800E3BB4.z;
            FOG();
            gfx_queue_sprite(&D_800E4260, D_800E4218[f->x1D]);
            D_800E3C14.x = D_800E4260.pos.x - D_800E3BF4[0].x;
            D_800E3C14.y = D_800E4260.pos.z - D_800E3BF4[0].y;
            for (j = 1; j < 4; j++) {
                D_800E4260.pos.x = D_800E3C14.x + D_800E3BF4[j].x;
                D_800E4260.pos.z = D_800E3C14.y + D_800E3BF4[j].y;
                FOG();
                gfx_queue_sprite(&D_800E4260, D_800E4218[f->x1D]);
            }
        }
    }
    s->pos = D_800E3C24;
}
