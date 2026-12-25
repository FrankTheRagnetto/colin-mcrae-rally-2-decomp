/* gfx_draw_weather - Draws the falling rain or snow in a player's view and, by day, the glare of the sun. On night stages it draws the rain or snow around every car, leaning with the movement of the camera. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V;
typedef struct { s32 state; s32 p0[7]; V a; V b; s32 p1[17]; } E;
typedef struct { u8 b[0x54]; } M;
extern s32 D_800D728C;
extern M D_800DACEC[];
extern E *D_800E422C;
extern u8 D_800E4258;
extern V D_800E4284[];
u8 race_is_taking_turns(void);
u8 track_is_night(void);
u8 race_get_view_count(void);
u8 race_is_shared_results_stage(void);
void math_get_matrix_position(V *, M *);
void math_get_matrix_z_axis(V *, M *);
s32 math_mul_fixed(s32, s32);
void gfx_draw_precipitation(s32, s32, E *);
void gfx_draw_sun_glare(s32, s32);

void gfx_draw_weather(s32 arg0, s32 arg1) {
    V p, d, v;
    s32 i;

    if (!track_is_night()) {
        E *e = &D_800E422C[arg1];

        if (e->state == 1 || e->state == 2) {
            gfx_draw_precipitation(arg1, arg1, e);
        }
        if (race_get_view_count() == 1 || race_is_shared_results_stage() || race_is_taking_turns()) {
            gfx_draw_sun_glare(arg0, arg1);
        }
    } else {
        math_get_matrix_position(&p, &D_800DACEC[arg1]);
        math_get_matrix_z_axis(&d, &D_800DACEC[arg1]);
        d.x = math_mul_fixed(d.x, 0xA0000);
        d.y = math_mul_fixed(d.y, 0xA0000);
        d.z = math_mul_fixed(d.z, 0xA0000);
        p.x += d.x;
        p.y += d.y;
        p.z += d.z;
        v.x = p.x - D_800E4284[arg1].x;
        v.y = p.y - D_800E4284[arg1].y;
        v.z = p.z - D_800E4284[arg1].z;
        v.x = math_mul_fixed(v.x, D_800D728C);
        v.y = math_mul_fixed(v.y, D_800D728C);
        v.z = math_mul_fixed(v.z, D_800D728C);
        D_800E4284[arg1] = p;
        for (i = 0; i < D_800E4258; i++) {
            E *e = &D_800E422C[i];

            if (e->state == 1 || e->state == 2) {
                e->a.x = e->b.x - v.x;
                e->a.y = e->b.y - v.y;
                e->a.z = e->b.z - v.z;
                gfx_draw_precipitation(i, arg1, e);
            }
        }
    }
}
