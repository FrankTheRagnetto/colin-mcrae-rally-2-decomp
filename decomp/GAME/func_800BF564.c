/* gfx_spawn_wet_wheel_spray - Throws mud or water from each wheel that slips on wet ground, in the colour of that ground, and dirties the tyres above about 30 mph. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V3;
typedef struct { u8 r, g, b, code; } Rgb;
typedef struct { u8 pad0[0x48]; u8 mtx[4]; } Cam;
typedef struct {
    u8 pad0[0x37C]; V3 w[4]; u8 pad3AC[0x32C]; Cam *cam; u8 pad6DC[0x14]; void *mtx; u8 pad6F4[0x130]; s32 a[4]; s32 b[4];
    u8 pad844[0x1F6]; s16 hA3A[20]; s16 hA62[39]; s16 hAB0; u8 padAB2[8]; s8 bABA; u8 padABB[0x3B]; u8 bAF6; u8 padAF7[0xD]; u8 b04[4]; u8 padB08[0xB]; u8 b13[4];
} Car;
extern s16 D_80013140[];
extern Rgb D_800D7338[];
extern u8 D_800D736C[], D_800D737C[];
extern s8 D_800D738C[][2];
extern s32 D_800E1C00, D_800E1C04, D_800E1C08, D_800E1C0C;
extern s8 D_800E1C1C[][4];
s32 math_mul_fixed(s32, s32);
s32 math_reciprocal_fixed(s32);
void math_rotate_vector(V3 *, V3 *, void *);
void math_scale_vector(V3 *, V3 *, s32);
s32 rand(void);
void gfx_spawn_particle(s32, V3 *, V3 *, s32, void *, Rgb *, u8, s32);
s32 func_8003E284(s32);
s32 trk_get_ground_shade(s16);
Car *car_get(s32);
s32 car_get_wheel_speed(Car *, u8, s32);
void car_add_tyre_dirt(s32, s32, s32, s32);
s32 gfx_get_wet_spray_kind(s16);
s32 trk_get_wetness_at_car(Car *);
#define ABS(v) ((v) < 0 ? -(v) : (v))
#define ADD(o, a, b) (o)->x = (a)->x + (b)->x; (o)->y = (a)->y + (b)->y; (o)->z = (a)->z + (b)->z
#define SET(o, a, b, c) (o).x = a; (o).y = b; (o).z = c
#define SIN(a) (D_80013140[(a) & 0xFFF] * 4)
#define COS(a) (D_80013140[((a) + 0x400) & 0xFFF] * 4)
#define RND ((rand() & 0x7FFF) * 2)

void gfx_spawn_wet_wheel_spray(s32 arg0) {
    V3 m[3];
    V3 v, pos, t;
    Rgb rgb;
    s32 y, i;
    s32 num, l, g, h;
    Car *c;
    s32 w, k, r, a, b, q, s, co, x, z, u, n, cnt; 

    num = 1;
    c = car_get(arg0);
    if (c->bAF6 == 0) return;
    for (w = 0; w < 4; w++) {
        if (c->b04[w] != 0) {
            k = gfx_get_wet_spray_kind(c->hA62[w]);
            r = trk_get_wetness_at_car(c);
            if (k >= 0 && (r != 0 || D_800D737C[k] != 0)) {
                D_800E1C1C[c->bABA][w]--;
                if (D_800E1C1C[c->bABA][w] <= 0) {
                    if (D_800D736C[k] == 0 && ABS(car_get_wheel_speed(car_get(arg0), w, 0)) > 0x1E0000) {
                        car_add_tyre_dirt(c->bABA, w, 0, 1);
                    }
                    D_800E1C1C[c->bABA][w] = D_800D738C[k][0] + (math_mul_fixed((D_800D738C[k][1] - D_800D738C[k][0]) << 16, r) >> 16);
                    if (c->b13[w] != 0) a = c->a[w];
                    else a = math_mul_fixed(c->a[w], 0x4CCC);
                     b = c->b[w];
                    n = ABS(a) + ABS(b);
                     if (c->b13[w] != 0 && n > 0x5999) {
                        if (w < 2) {
                            x = COS(c->hAB0);
                            z = SIN(c->hAB0);
                            m[0].x = math_mul_fixed(a, x);
                            m[0].y = 0;
                            m[0].z = math_mul_fixed(a, -z);
                            t.x = math_mul_fixed(b, z);
                            t.y = 0;
                            t.z = math_mul_fixed(b, x);
                            if (D_800D736C[k] != 0) {
                                math_scale_vector(&m[0], &m[0], 0x20000);
                                math_scale_vector(&t, &t, 0x8000);
                            }
                            ADD(&t, &t, &m[0]);
                            t.y = 0;
                         } else {
                            t.x = a;
                            t.y = 0;
                            t.z = b;
                            if (D_800D736C[k] != 0) {
                                t.x = math_mul_fixed(t.x, 0x20000);
                                t.z = math_mul_fixed(t.z, 0x8000);
                            }
                        }
                        n = math_reciprocal_fixed(func_8003E284(math_mul_fixed(t.x, t.x) + math_mul_fixed(t.z, t.z)) * 4);
                        m[0].x = math_mul_fixed(n, t.x);
                        m[0].y = 0;
                        m[0].z = math_mul_fixed(n, t.z);
                        SET(m[1], 0, 0x10000, 0);
                        SET(m[2], -m[0].z, 0, m[0].x);
                        t = c->w[w];
                        t.y -= 0x5999;
                        math_rotate_vector(&pos, &t, c->mtx);
                        y = pos.y - 0x1999;
                        for (i = 0; i < num; i++) {
                            x = RND;
                            z = RND;
                            u = RND;
                            x = D_800E1C00 - math_mul_fixed(x, D_800E1C04);
                            z = D_800E1C00 - math_mul_fixed(z, D_800E1C04);
                            u = D_800E1C08 - math_mul_fixed(u, D_800E1C08);
                            if (RND > 0x8000) u = -u;
                            n = math_mul_fixed(math_mul_fixed(func_8003E284(math_mul_fixed(a, a) + math_mul_fixed(b, b)) * 4, 0x8000), D_800E1C0C);
                            if (n > 0x10000) n = 0x10000;
                            x = math_mul_fixed(x, n);
                            z = math_mul_fixed(z, n);
                            u = math_mul_fixed(u, n);
                            if (D_800D736C[k] != 0) {
                                x = math_mul_fixed(x, 0x20000);
                                z = math_mul_fixed(z, 0x8000);
                                u = math_mul_fixed(u, 0xB333);
                            }
                            SET(v, 0, 0, 0);
                            math_scale_vector(&t, &m[0], x);
                            ADD(&v, &v, &t);
                            math_scale_vector(&t, &m[1], z);
                            ADD(&v, &v, &t);
                            math_scale_vector(&t, &m[2], u);
                            ADD(&v, &v, &t);
                            x = v.x;
                            u = v.z;
                            cnt = 0;
                            if (w < 2) {
                                if (x < 0) cnt = 1;
                            } else {
                                if (x > 0) cnt = 1;
                            }
                            if (!(w & 1)) {
                                if (u < 0) cnt++;
                            } else {
                                if (u > 0) cnt++;
                            }
                            if (cnt < 2) {
                                n = ~((trk_get_ground_shade(c->hA3A[w]) * 255) >> 16);
                                math_rotate_vector(&t, &v, c->mtx);
                                rgb = D_800D7338[k];
                                l = D_800D7338[k].r * 2;
                                if (l >= 0x100) l = 0xFF;
                                rgb.r = l;
                                l = D_800D7338[k].g * 2;
                                if (l >= 0x100) l = 0xFF;
                                rgb.g = l;
                                l = D_800D7338[k].b * 2;
                                if (l >= 0x100) l = 0xFF;
                                rgb.b = l;
                                if (D_800D736C[k] != 0) gfx_spawn_particle(0x1D, &pos, &t, y, c->cam->mtx, &rgb, n, 0);
                                else gfx_spawn_particle(0x1E, &pos, &t, y, c->cam->mtx, &rgb, n, 0);
                            }
                        }
                    }
                }
            }
        }
    }
}
