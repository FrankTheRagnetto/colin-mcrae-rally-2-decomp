/* gfx_pick_light_for_time - Works out the sky and light colours for a given clock time and weather, by mixing the ready-made sets for the two nearest times of day. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 b[0x60]; } Light;
typedef struct { u8 a, b; } Pr;
extern u16 D_800D8DA4[];
extern Pr D_800D8E4C[];
extern s32 D_800D8E60[];
extern Light D_800E3FA0;
extern Light D_800E4000;
s32 *track_get_stage_weather(u8);
u8 track_get_stage(void);
s32 math_div_fixed(s32, s32);
void gfx_blend_light_settings(Light *, Light *, Light *, s32);

Light *gfx_pick_light_for_time(u16 arg0, s32 arg1, Light **arg2) {
    Light a, b;
    Light *out = NULL;
    Light *p0, *p1, *q0, *q1;
    s32 *set;
    s32 i, cur, prev, k, t0, t1, t2, h, w, f, m; s32 a1, b1; s32 x0, x1, x2, x3; Pr *q; s32 *wp;

    set = track_get_stage_weather(track_get_stage());
    cur = -1;
    if (arg1 == 0) {
        k = set[0];
    } else {
        k = set[1];
    }
    for (i = 0; i < 12; i++) {
        if (D_800D8DA4[i] >= arg0) {
            cur = i;
            i = 12;
        }
    }
    if (cur != -1) {
        prev = cur - 1;
        if (prev < 0) {
            prev = cur + 11;
            t0 = 0;
        } else {
            h = (u16)(D_800D8DA4[prev] / 100);
            t0 = h * 0x3C0000;
            h = D_800D8DA4[prev] - h * 100;
            t0 += h << 16;
        }
        h = (u16)(D_800D8DA4[cur] / 100);
        t1 = h * 60 << 16;
        h = D_800D8DA4[cur] - h * 100;
        t1 += h << 16;
        h = (u16)(arg0 / 100);
        t2 = h * 60 << 16;
        h = arg0 - h * 100;
        f = t1 - t0;
        if (h < 60) {
            t2 += h << 16;
            f = math_div_fixed(t2 - t0, f);
            if (f > 0x10000) {
                f = 0x10000;
            } else if (f < 0) {
                f = 0;
            }
            a1 = D_800D8E4C[k].a; w = D_800D8E60[k]; b1 = D_800D8E4C[k].b; x0 = prev + a1 * 12; x1 = prev + b1 * 12; x2 = cur + a1 * 12; x3 = cur + b1 * 12;
            p0 = arg2[x0]; p1 = arg2[x1]; q0 = arg2[x2]; q1 = arg2[x3];
            if (p0 != NULL && p1 != NULL && q0 != NULL && q1 != NULL) {
                if (arg1 == 0) {
                    out = &D_800E4000;
                } else {
                    out = &D_800E3FA0;
                }
                gfx_blend_light_settings(&a, p0, p1, w);
                gfx_blend_light_settings(&b, q0, q1, w);
                gfx_blend_light_settings(out, &a, &b, f);
            }
        }
    }
    return out;
}
