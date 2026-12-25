/* gfx_init_precipitation - Prepares the falling rain or snow: shares 17 drops or flakes among the views and scatters them at random in a box in front of each camera, or in front of each car at night. */
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { u8 m[0x54]; } Cam;
typedef struct {
    s32 x0, x4; V pos, old; u8 pad20[0xC]; V vel; u8 pad38[0x1C];
    s32 x54, x58, x5C, x60, x64, x68, x6C, x70; s16 n, first; u8 x78; u8 pad79[3];
} Snow;
typedef struct { V p; s32 xC, x10, x14, x18; u8 x1C, x1D; u8 pad1E[2]; } Flake;
typedef struct { u8 pad0[0x2A4]; V pos; u8 pad2B0[0x6C]; V dir; } Car;
extern Cam D_800DACEC[];
extern Car *D_800DE5D0[];
extern s32 D_800E3D34;
extern s32 D_800E3D38;
extern Flake D_800E3D54[];
extern Snow *D_800E422C;
extern u8 D_800E4258;
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
u8 track_is_night(void);
void math_get_matrix_position(V *, Cam *);
void math_get_matrix_z_axis(V *, Cam *);
s32 rand(void);

#define RND() ((rand() & 0x7FFF) * 2)

static inline void scale(V *v, s32 k) {
    v->x = math_mul_fixed(v->x, k);
    v->y = math_mul_fixed(v->y, k);
    v->z = math_mul_fixed(v->z, k);
}

void gfx_init_precipitation(void) {
    V d, o;
    s32 i, j, n;
    Snow *s;
    Flake *f;
    Car *c;

    n = D_800E4258;
    D_800E3D34 = math_div_fixed(n << 16, 0x110000);
    for (i = 0; i < n; i++) {
        s = &D_800E422C[i];
        s->n = 17 / n;
        s->first = 17 / n * i;
        s->x58 = s->x5C = math_mul_fixed(math_mul_fixed(D_800E3D38, s->x54), s->n << 16);
        s->x60 = 0x10000;
        s->x78 = 0;
        s->x64 = 0x10000;
        s->x68 = 0x10000;
        s->vel.x = 0;
        s->vel.y = 0;
        s->vel.z = 0;
        if (!track_is_night()) {
            math_get_matrix_position(&s->pos, &D_800DACEC[i]);
            math_get_matrix_z_axis(&d, &D_800DACEC[i]);
        } else {
            c = D_800DE5D0[i];
            s->pos = c->pos;
            d = c->dir;
        }
        if (!track_is_night()) {
            d.x = math_mul_fixed(d.x, 0xA0000);
            d.y = math_mul_fixed(d.y, 0xA0000);
            d.z = math_mul_fixed(d.z, 0xA0000);
        } else {
            d.x = math_mul_fixed(d.x, 0xE0000);
            d.y = math_mul_fixed(d.y, 0xE0000);
            d.z = math_mul_fixed(d.z, 0xE0000);
        }
        s->pos.x += d.x;
        s->pos.y += d.y;
        s->pos.z += d.z;
        s->old = s->pos;
        o.x = s->pos.x - 0x60000;
        o.y = s->pos.y - 0x60000;
        o.z = s->pos.z - 0x60000;
        for (j = 0; j < s->n; j++) {
            f = &D_800E3D54[s->first + j];
            f->p.x = math_mul_fixed(RND(), 0x60000);
            f->p.y = math_mul_fixed(RND(), 0xC0000);
            f->p.z = math_mul_fixed(RND(), 0x60000);
            f->p.x += o.x;
            f->p.y += o.y;
            f->p.z += o.z;
            f->x1C = 0x4B;
            f->xC = math_mul_fixed(RND(), 0x40000);
            f->x10 = RND();
            f->x14 = math_mul_fixed(RND(), 0x1680000);
            f->x18 = RND();
            f->x1D = rand() % 3;
        }
    }
}
