/* gfx_spawn_wheel_side_spray - Throws a spray to the left or right of the first car's wheels on two special kinds of ground. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 r, g, b, a; } C;
typedef struct { u8 p[0x54]; } M;
typedef struct {
    u8 p0[0x2A4];
    Vec v2A4;
    u8 p2B0[0x6C];
    Vec v31C;
    u8 p328[0xC0];
    Vec v3E8[4];
    u8 p418[0x632];
    s16 fA4A[4];
    u8 pA52[0x6C];
    s8 fABE;
    u8 pABF[0x45];
    u8 fB04[4];
} Car;
extern C D_8005B790;
extern u8 D_8005B7B8;
extern M D_800DACEC[];
extern Car *D_800DE5D0[];
extern Vec D_800DECA4[][4];
extern Vec D_800DECBC[][4];
extern Vec D_800DECD4[][4];
extern u8 D_800DED24[][4];
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
void math_scale_vector(Vec *, Vec *, s32);
s32 math_dot_product(Vec *, Vec *);
void math_get_matrix_z_axis(Vec *, M *);
s32 rand(void);
void gfx_spawn_particle(s32, Vec *, Vec *, s32, s32, C *, s32, s32 *);
s32 car_get_wheel_speed(Car *, u8, s32);
u8 gfx_get_falling_weather(s32);
s32 gfx_get_rain_amount(s32);
static __inline__ s32 Rnd(void) { return (rand() & 0x7FFF) * 2; }
#define RND Rnd()
#define ABS(x) ((x) < 0 ? -(x) : (x))

static __inline__ s32 Level(s32 i) {
    if (gfx_get_falling_weather(i) == 1) return math_mul_fixed(gfx_get_rain_amount(i), 0xFF0000) >> 16;
    return 0;
}

void gfx_spawn_wheel_side_spray(s32 arg0) {
    C c = D_8005B790;
    Vec p;
    Vec q;
    Vec d;
    Vec r;
    Vec e;
    Vec a;
    Vec b;
    Vec f;
    s32 n;
    u8 back;
    u8 on;
    u8 slip;
    s32 left;
    u8 dusty;
    u8 s;
    u8 *z;
    s32 lim;
    s32 i, j, k, t, emit, kind, lvl, o; u8 m;
    Car *car;

    if (arg0 > 0) return;
    car = D_800DE5D0[arg0];
    on = 0; z = &D_8005B7B8; lim = 0x1E0000;
    for (i = 0; i < 4; i++) {
        emit = 0;
        kind = 0;
        left = 0;
        if (i == 0 || i == 2) left = 1;
        d.x = (D_800DECA4[arg0] + i)->x - (D_800DECD4[arg0] + i)->x;
        m = i & 2;d.y = (D_800DECA4[arg0] + i)->y - (D_800DECD4[arg0] + i)->y;
        d.z = (D_800DECA4[arg0] + i)->z - (D_800DECD4[arg0] + i)->z;
         back = 0; o = i ^ 1; if ((car->fABE == 7 && m) || (car->fABE != 7 && !m)) back = 1;
        k = car->fA4A[i];
        slip = k == 0xE || k == 0xF;
        dusty = 0;
        if (k == 0x18 || k == 0x19 || k == 0x2A) dusty = 1;
        lvl = Level(arg0);
        if (lvl >= 0x1F && dusty) {
            kind = 0xC;
            c.a = lvl;
            on = 0;
        }
        n = 1;
        if (slip) {
            c.a = 0xFF;
            on = 1;
            math_get_matrix_z_axis(&e, &D_800DACEC[arg0]);
            { s32 r = math_dot_product(&e, &car->v31C); if (r < 0) r = left ^ 1; else r = left; if ((u8)r) kind = 0xE; else kind = 0xF; }            if (RND <= 0x7FFF) {
                if (!back) {
                    if (RND <= 0x7FFF) kind = 0xE;
                    else kind = 0xF;
                } else {
                    n = 0;
                }
            }
        }
        
        if (on) emit = 1;
        if (!car->fB04[i]) emit = 0;
        t = ABS(car_get_wheel_speed(car, 0, 0));
        if (t < 0x1E0000) {
            t = math_div_fixed(t, 0x1E0000);
            if (t < RND) emit = 0;
        }
        if (arg0 > 0 && RND > 0x8000) emit = 0;
        if (emit) {
            for (j = 0; j < n; j++) {
                math_scale_vector(&r, &d, -RND);
                if (!back && slip) {
                    if (kind == 0xE || kind == 0xF) {
                        t = RND;
                        t = math_div_fixed(t, RND * 9 + 0x1547A);
                        t = math_div_fixed(t, RND * 14 + 0x30000);
                    math_scale_vector(&p, &D_800DECA4[arg0][o], t);
                    math_scale_vector(&q, &D_800DECA4[arg0][i], 0x10000 - t);
                    p.x += q.x;
                    p.y += q.y;
                    p.z += q.z;
                    } else {
                        t = RND;
                        do { if (!*z) t = math_div_fixed(t, RND * 9 + 0x1547A); } while (0);
                    math_scale_vector(&p, &D_800DECA4[arg0][o], t);
                    math_scale_vector(&q, &D_800DECA4[arg0][i], 0x10000 - t);
                    p.x += q.x;
                    p.y += q.y;
                    p.z += q.z;
                    }
                } else {
                    t = RND;
                    t = math_div_fixed(t, RND * 9 + 0x1547A);
                    do { if (!*z) t = math_div_fixed(t, RND * 14 + 0x30000); } while (0);
                    math_scale_vector(&p, &D_800DECA4[arg0][o], t);
                    math_scale_vector(&q, &D_800DECA4[arg0][i], 0x10000 - t);
                    p.x += q.x;
                    p.y += q.y;
                    p.z += q.z;
                    p.x += r.x;
                    p.y += r.y;
                    p.z += r.z;
                }
                if (car->fABE != 7) {
                    a.x = p.x - car->v2A4.x;
                    a.y = p.y - car->v2A4.y;
                    a.z = p.z - car->v2A4.z;
                    b.y = car->v3E8[i].y / 10;
{ s32 g = arg0; f.x = D_800DECBC[g]->x - D_800DECA4[g]->x; f.y = D_800DECBC[g]->y - D_800DECA4[g]->y; f.z = D_800DECBC[g]->z - D_800DECA4[g]->z; }                    math_scale_vector(&f, &f, 0x1999);
                    a.x += f.x;
                    a.y += f.y;
                    a.z += f.z;
                    if (kind == 0xE || kind == 0xF) {
                        do { b.x = -car->v3E8[i].x / 5; } while (0);
do { b.z = -car->v3E8[i].z / 5; } while (0);
                    } else if (i == 2 || i == 3) {
                        do { b.x = -car->v3E8[i].x / 3; } while (0);
do { b.z = -car->v3E8[i].z / 3; } while (0);
                    } else {
                        b.x = -(car->v3E8[i].x * 2) / 3;
                        b.z = -(car->v3E8[i].z * 2) / 3;
                    }
                    t = car_get_wheel_speed(car, 2, 0);
                    if (t > lim) {
                        t = math_div_fixed(lim, t);
                        b.x = math_mul_fixed(b.x, t);
                        b.y = math_mul_fixed(b.y, t);
                        b.z = math_mul_fixed(b.z, t);
                    }
                    if (kind == 0xD) {
                        b.x = car->v3E8[i].x / 3;
                        b.y = car->v3E8[i].y / 3;
                        b.z = car->v3E8[i].z / 3;
                        gfx_spawn_particle(kind, &p, &b, p.y - 0x630000, 0, &c, D_800DED24[arg0][i], &arg0);
                    } else {
                        gfx_spawn_particle(kind, &a, &b, a.y - 0x10000, 0, &c, D_800DED24[arg0][i], &arg0);
                    }
                }
            }
        }
    }
}
