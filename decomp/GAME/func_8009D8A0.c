/* car_react_to_scenery_hit - Applies the result of hitting scenery: stops the car's movement into the object, makes it spin, adds damage and, if the hit is hard enough, sends it into a roll. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z, w; } Vec;
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 k; s32 pad; V3 p; } Hit;
typedef struct { s32 pad0[3]; s32 flags; } Info;
typedef struct { s32 pad0[4]; Info *info; } Obj;
typedef struct {
    u8 pad0[0x1D8]; V3 v1D8; u8 pad1E4[0x60]; V3 v244[8]; V3 v2A4; u8 pad2B0[0x70];
    s32 m320; u8 pad324[8]; s32 m32C; u8 pad330[8]; s32 m338; u8 pad33C[0x88];
    V3 pos; u8 pad3D0[0xC]; V3 v3DC; u8 pad3E8[0x198];
    V3 v580; V3 v58C; V3 v598; u8 pad5A4[0x14C]; s32 t6F0; u8 pad6F4[0x220]; s32 t914; u8 pad918[0x15A];
    s16 a72[5]; s16 a7C[5]; u8 padA86[0x58]; s8 nADE, nADF; u8 padAE0[0x12]; u8 bAF2; u8 padAF3[0x26]; u8 bB19, bB1A;
} Car;
extern s32 D_800D6EC4;
extern V3 D_800DD41C;
extern s32 D_800DD428, D_800DE364;
extern s8 D_800DE02C, D_800DE030, D_800DE040, D_800DE044;
extern V3 D_800DE074[];
extern u8 D_800DE0E8;
extern s32 D_800DE0F4[];
void car_clamp_hit_point();
void math_cross_product();
void math_rotate_vector();
void math_rotate_vector_inverse();
void math_scale_vector();
s32 math_dot_product();
s32 math_mul_fixed(s32, s32);
void car_handle_impact();
void car_limit_collision_spin();
u8 race_is_cheat_on(s32);
#define ADD(a, b) ((a).x += (b).x, (a).y += (b).y, (a).z += (b).z)
#define SUB(a, b) ((a).x -= (b).x, (a).y -= (b).y, (a).z -= (b).z)
#define ABS(v) ((v) < 0 ? -(v) : (v))

s32 car_react_to_scenery_hit(Car *c, Obj **o, s32 unused, s32 id) {
    Vec d, r, n, f, t, p;
    s32 a, b, ret, v, k, i, q; u8 found;

    c->v598.y = 0;
    car_clamp_hit_point(&c->v598, &c->v1D8, 1);
    math_cross_product(&r, &c->v3DC, &c->v598);
    math_rotate_vector(&p, &r, c->t6F0);
    ADD(p, c->pos);
    ret = b = a = 0;
    if (c->bAF2 == 0 && c->bB19 == 0) {
        v = ABS(math_dot_product(&p, &D_800DD41C));
        if (D_800DD428 < v) {
            b = a = 1;
        } else if (D_800DE364 < v) {
            a = 1;
            b = 0;
        }
    }
    q = math_dot_product(&p, &D_800DD41C);
    k = math_mul_fixed(q, 0) - q;
    if (((*o)->info->flags & 0x02000000) && ABS(k) > 0) {
        ret = 1;
        b = 0;
        k = math_mul_fixed(k, 0x28F);
    }
    math_scale_vector(&d, &D_800DD41C, k);
    math_scale_vector(&d, &d, D_800D6EC4);
    math_rotate_vector_inverse(&r, &d, c->t6F0);
     ADD(c->v580, d);
    found = 0;
    for (i = 0; i < c->nADE; i++) {
        if (c->a72[i] == id) {
            found = 1;
            break;
        }
    }
    if (!(u8)found) {
        if (D_800DE0E8) {
            if (D_800DE044) {
                car_handle_impact(c, &c->v244[D_800DE040], &D_800DD41C, 0, 0, 0);
            } else if (D_800DE030) {
                car_handle_impact(c, &D_800DE074[D_800DE02C], &D_800DD41C, 0, 2, 0);
            }
        } else {
            car_handle_impact(c, D_800DE0F4, &D_800DD41C, D_800DE0F4[-2], 1, 0);
        }
    }
    math_rotate_vector(&t, &c->v598, c->t6F0);
    ADD(t, c->v2A4);
    if (!(u8)ret && (u8)a) {
        c->bB19 = 1;
        c->t914 = 0x10000;
        c->bB1A = 1;
    }
    c->v598.y = 0;
    if (!(u8)a) {
        math_cross_product(&f, &r, &c->v598);
        { Vec *z = &f; if (D_800DE0E8) {
            math_scale_vector(z, z, 0x18000);
        } else {
            math_scale_vector(z, z, 0x30000);
        
}}    } else if ((u8)b) {
        n.x = -c->m320;
        n.y = -c->m32C;
        n.z = -c->m338;
        math_scale_vector(&n, &n, 0x40000);
        ADD(n, c->v598);
        math_cross_product(&f, &r, &n);
        math_scale_vector(&f, &f, 0x40000);
        c->pos.y += 0x4000;
    } else {
        n.x = -c->m320;
        n.y = -c->m32C;
        n.z = -c->m338;
        math_scale_vector(&n, &n, 0x10000);
        ADD(n, c->v598);
        math_cross_product(&f, &r, &n);
        math_scale_vector(&f, &f, 0x40000);
    }
    do { ADD(c->v58C, f); } while (0);
    { V3 *z = &c->v58C; car_limit_collision_spin(z); }
    if (c->nADF < 5) {
        c->a7C[c->nADF] = id;
        c->nADF++;
    }
    if (race_is_cheat_on(4)) {
        SUB(c->v580, d);
        ADD(c->pos, d);
        ADD(c->pos, d);
    }
    return ret;
}
