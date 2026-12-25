/* car_scrape_bumper_sparks - Throws out sparks or bits where the hanging end of a bumper drags along a hard surface, stronger the faster it slides. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V3;
typedef struct { u8 pad0[0x1C]; V3 pos; u8 pad28[0x24]; u8 lo4C : 4; u8 type : 4; u8 pad4D[0x43]; s32 f90; } Car;
typedef struct { s32 a, b, c; } Tri;
typedef struct { u8 pad0[0x16C]; struct { s32 h, w, c; } t[1]; } Tab;
typedef struct { u8 pad0[0x448]; V3 v; u8 pad454[0x29C]; s32 f6F0; u8 pad6F4[0x356]; s16 fA4A[1]; } Glb;
extern u8 D_800DA504[];
extern Glb *D_800DA540;
extern Tab *D_800DA544;
extern Car *D_800DA548;
u8 trk_is_sparking_ground(s32, s32, s32);

void car_scrape_bumper_sparks(V3 *arg0, u8 arg1) {
    V3 d;
    struct { V3 n; V3 v; } c;
    V3 r;
    V3 p;
    s32 t;

    if (trk_is_sparking_ground(D_800DA540->fA4A[arg1], 0, 0)) {
        p = D_800DA548->pos;
        p.y -= math_mul_fixed(0x20000, D_800DA544->t[D_800DA504[D_800DA548->type]].h);
        if (D_800DA548->pos.z > 0) {
            math_scale_vector(&d, &D_800DA548->f90, -math_mul_fixed(0x1CCCC, D_800DA544->t[D_800DA504[D_800DA548->type]].w));
        } else {
            math_scale_vector(&d, &D_800DA548->f90, math_mul_fixed(0x1CCCC, D_800DA544->t[D_800DA504[D_800DA548->type]].w));
        }
        p.x += d.x;
        p.y += d.y;
        p.z += d.z;
        math_rotate_vector(&d, &p, D_800DA540->f6F0);
        t = math_vector_length(arg0);
        if (t > 0) {
            math_divide_vector(&c.n, arg0, -t);
            t = math_mul_fixed(t, 0x50000);
            if (t > 0x10000) {
                t = 0x10000;
            }
            if (t >= 0x3334) {
                c.v = D_800DA540->v;
                math_cross_product(&r, &c.n, &c.v);
                math_divide_vector(&r, &r, math_vector_length(&r));
                gfx_spawn_impact_particles(t, &d, D_800DA540, &c.n, 0x40000, 0x6666);
            }
        }
    }
}
