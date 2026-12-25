/* gfx_present_frame - Finishes a picture: waits for the drawing to end and for the right moment, puts it on screen, then prepares the other picture buffer for the next one. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { u8 b[0x5C]; } DRAW;
typedef struct { RECT disp, screen; u8 b[4]; } DISP;
typedef struct { DRAW draw; DISP disp; u32 ot[0x802]; u32 end; } DB;
typedef struct { u16 a; u16 cur; s16 w, h; u8 p[0x58]; DB d[2]; s8 sx, sy; } Env;
typedef struct { s32 a, b, c; } T;
typedef struct { u16 v[2]; struct { u16 v; } *p; } P;
extern s32 D_800499F0;
extern s32 D_800499F4;
extern s32 D_800499F8;
extern s32 D_800499FC;
extern Env *D_80049A00;
extern u8 D_80049A5C;
extern u8 D_80049A5D;
extern u8 D_80049A5E;
extern u8 D_80049ED4;
extern s16 D_80050820;
extern s32 D_80050824;
extern T D_80050828[];
extern P D_80050840[];
extern T D_80050850[];
extern T D_80050868[];
extern T D_80050880[];
void gfx_before_present_do_nothing(void);
void gfx_update_race_textures(void);
s32 gfx_measure_frame_time(void);
void AddPrim(u32 *, T *);
void gfx_begin_draw_lists(u32 *, s32);
void DrawOTag_v2(u32 *);
void DrawSync_v2(s32);
s32 GetRCnt(u32);
void PutDispEnv_v5(DISP *);
void PutDrawEnv_v3(DRAW *);
void SetDispMask_v3(s32);
s32 VSync_v3(s32);

void gfx_present_frame(void) {
    s32 cur = D_80049A00->cur;
    s32 next;
    s32 i;
    

    if (D_800499FC > 0) {
        gfx_before_present_do_nothing();
    }
    next = D_80049A00->cur ^= 1;
    DrawSync_v2(0);
    gfx_update_race_textures();
    AddPrim(&D_80049A00->d[cur].ot[0], &D_80050868[cur]);
    AddPrim(&D_80049A00->d[cur].ot[0], &D_80050880[cur]);
    AddPrim(&D_80049A00->d[cur].ot[0x801], &D_80050828[cur]);
    AddPrim(&D_80049A00->d[cur].ot[0x801], &D_80050850[cur]);
    if (D_80049A5E) {
        u32 *p = (u32 *)(cur * sizeof(DB) + (u32)D_80049A00 + 0x20D4);
        u32 *q = p;
        u32 *t;
        u8 used;
        s32 n;

        for (n = 0x802; n >= 2; n--) {
            t = p - 1;
            used = 0;
            while (t != (u32 *)((*p & 0xFFFFFF) | 0x80000000)) {
                used = 1;
                p = (u32 *)((*p & 0xFFFFFF) | 0x80000000);
            }
            if (!used) {
                *q = (*q & 0xFF000000) | ((u32)t & 0xFFFFFF);
            } else {
                q = p;
            }
            p = t;
        }
    }
    D_800499F4 = VSync_v3(-1) - D_800499F0;
    D_800499F4 = D_800499F4 < 0 ? 0 : D_800499F4;
    while (D_800499F0 - VSync_v3(-1) > 0) {
        VSync_v3(0);
    }
    D_800499F0 = VSync_v3(-1) + D_800499F8;
    D_80050824 = gfx_measure_frame_time();
    D_80050820 = GetRCnt(0xF2000001);
    PutDispEnv_v5(&D_80049A00->d[cur].disp);
    PutDrawEnv_v3(&D_80049A00->d[cur].draw);
    if (D_80049A5D == 0) {
        SetDispMask_v3(1);
    } else {
        D_80049A5D = 0;
    }
    DrawOTag_v2(D_80049A00->d[cur].ot + 0x801);
    D_80049A00->d[cur].disp.screen.x = D_80049A00->sx;
    D_80049A00->d[cur].disp.screen.y = D_80049A00->sy;
    gfx_begin_draw_lists(D_80049A00->d[next].ot, 0x802);
    for (i = 0; i < D_80049A5C; i++) {
        D_80050840[i].p->v = D_80050840[i].v[cur];
    }
    D_80049ED4 = 1;
}
