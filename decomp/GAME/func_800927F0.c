/* gfx_spawn_impact_particles - Throws out a random burst of small particles where a car scrapes or hits something; the harder the hit, the faster they fly. Not used when rival cars are on track, nor for the ghost. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V3;
typedef struct { u8 pad[0x48]; V3 f48; } Mtx;
typedef struct { u8 p0[0x469]; u8 f469, f46A; } Fx;
typedef struct { u8 p0[0x6D8]; Mtx *f6D8; u8 p1[0xABA - 0x6DC]; s8 fABA; u8 p2[0xB1C - 0xABB]; u8 fB1C; } Car;
extern Fx *D_800DB634[];
u8 race_has_rival_cars(void);
s32 rand(void);
void gfx_spawn_particle(s32, V3 *, V3 *, s32, V3 *, s32, s32, Car *);
#define RND ((rand() & 0x7FFF) * 2)

void gfx_spawn_impact_particles(s32 arg0, V3 *arg1, Car *arg2, V3 *arg3, s32 arg4, s32 arg5) {
    s32 k[3];
    V3 v[3];
    V3 p;
    s32 n, i, j;
    Fx *fx = D_800DB634[arg2->fABA];
    u8 hit = 0;

    if (!race_has_rival_cars() && arg2->fB1C == 0) {
        n = (math_mul_fixed(arg4, RND) >> 16) + 1;
        k[0] = math_mul_fixed(0x3333, arg0);
        k[1] = math_mul_fixed(0x1999, arg0);
        k[2] = math_mul_fixed(0xCCC, arg0);
        for (i = 0; i < n; i++) {
            for (j = 0; j < 3; j++) {
                math_scale_vector(&v[j], &arg3[j], math_mul_fixed(RND, k[j]));
            }
            if (RND <= 0x7FFF) {
                    v[0].x = v[0].x + v[1].x;
                    v[0].y = v[0].y + v[1].y;
                    v[0].z = v[0].z + v[1].z;
            } else {
                    v[0].x = v[0].x - v[1].x;
                    v[0].y = v[0].y - v[1].y;
                    v[0].z = v[0].z - v[1].z;
            }
            if (RND <= 0x7FFF) {
                    p.x = v[0].x + v[2].x;
                    p.y = v[0].y + v[2].y;
                    p.z = v[0].z + v[2].z;
            } else {
                    p.x = v[0].x - v[2].x;
                    p.y = v[0].y - v[2].y;
                    p.z = v[0].z - v[2].z;
            }
            if (RND < arg5) {
                if (fx->f469 < 8) {
                    gfx_spawn_particle(0x1B, arg1, &p, arg1->y - 0x1999, &arg2->f6D8->f48, 0, 0, arg2);
                } else {
                    gfx_spawn_particle(0x1A, arg1, &p, arg1->y - 0x1999, &arg2->f6D8->f48, 0, 0, 0);
                }
                hit = 1;
            } else {
                gfx_spawn_particle(0x1A, arg1, &p, arg1->y - 0x1999, &arg2->f6D8->f48, 0, 0, 0);
            }
        }
        if (hit) {
            fx->f46A = 1;
            if (fx->f469 < 0xFE) {
                fx->f469 += 2;
            }
        }
    }
}
