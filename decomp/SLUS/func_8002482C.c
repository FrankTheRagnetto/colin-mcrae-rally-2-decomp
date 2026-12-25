/* gfx_set_video_mode - Sets the picture size from a table of screen modes and prepares the two picture buffers, blanking the screen meanwhile; tall modes use the interlaced picture. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { RECT clip; s16 ofs[2]; RECT tw; u16 tpage; u8 dtd, dfe, isbg, r, g, b; u8 dr[0x40]; } DRAW;
typedef struct { RECT disp, screen; u8 isinter, isrgb24, p0, p1; } DISP;
typedef struct { DRAW draw; DISP disp; u32 ot[0x802]; u32 end; } DB;
typedef struct { u16 a; u16 cur; s16 w, h; u8 p0[0x14]; RECT r1C; u8 p1[0x10]; s16 f34; u8 p2[0xE]; RECT r44; u8 p3[0x10]; s16 f5C; DB d[2]; s8 sx, sy; } Env;
typedef struct { s32 a; s16 w, h; } Mode;
extern Env *D_80049A00;
extern s32 D_80049A04;
extern s32 D_80049A08;
extern Mode D_80049A10[];
extern u8 D_80049A5D;
void PutDispEnv_v5(DISP *);
void PutDrawEnv_v3(DRAW *);
void SetDispMask_v3(s32);
void VSync_v3(s32);
void SetDefDrawEnv(DRAW *, s32, s32, s32, s32);
void SetDefDispEnv(DISP *, s32, s32, s32, s32);
void gfx_begin_draw_lists(u32 *, s32);

static __inline__ void sofs(s8 x, s8 y) { D_80049A00->d[0].disp.screen.x = D_80049A00->d[1].disp.screen.x = x; D_80049A00->d[0].disp.screen.y = D_80049A00->d[1].disp.screen.y = y; }
static __inline__ void sdfe(u8 v) { D_80049A00->d[0].draw.dfe = D_80049A00->d[1].draw.dfe = v; }
static __inline__ void sdtd(u8 v) { D_80049A00->d[0].draw.dtd = D_80049A00->d[1].draw.dtd = v; }
static __inline__ void sbg(u8 v) { D_80049A00->d[0].draw.isbg = D_80049A00->d[1].draw.isbg = v; }
static __inline__ void sint(u8 v) { D_80049A00->d[0].disp.isinter = D_80049A00->d[1].disp.isinter = v; }
void gfx_set_video_mode(s32 arg0) {
    s32 w, h, n, top;
    u8 inter, old;

    h = D_80049A10[arg0].h;
    inter = h > 256;
    old = D_80049A00->d[0].disp.isinter;
    D_80049A5D = 1;
    w = D_80049A10[arg0].w;
    n = D_80049A00->cur ^= 1;
    D_80049A00->d[n].disp.disp.h = h;
    D_80049A00->d[n].disp.isinter = 0;
    VSync_v3(0);
    SetDispMask_v3(0);
    PutDispEnv_v5(&D_80049A00->d[n].disp);
    VSync_v3(0);
    if ((!inter && old) || (inter && !old)) {
        VSync_v3(15);
    }
    D_80049A00->w = w;
    top = inter ? 0 : 256;
    D_80049A00->h = h;
    SetDefDrawEnv(&D_80049A00->d[0].draw, 0, top, w, h);
    SetDefDrawEnv(&D_80049A00->d[1].draw, 0, 0, w, h);
    if (inter) {
        SetDefDispEnv(&D_80049A00->d[0].disp, 0, 2, w, h - 2);
        SetDefDispEnv(&D_80049A00->d[1].disp, 0, 2, w, h - 2);
    } else {
        SetDefDispEnv(&D_80049A00->d[0].disp, 0, 0, w, h);
        SetDefDispEnv(&D_80049A00->d[1].disp, 0, top, w, h);
    }
    D_80049A00->r1C = D_80049A00->d[0].disp.screen;
    D_80049A00->f34 = 2;
    D_80049A00->r44 = D_80049A00->d[0].draw.clip;
    sofs(D_80049A00->sx, D_80049A00->sy);
    D_80049A00->f5C = 2;
    sdfe(0);
    sdtd(1);
    sbg(0);
    D_80049A00->d[0].disp.isinter = D_80049A00->d[1].disp.isinter = (inter ? 1 : 0);
    VSync_v3(0);
    PutDrawEnv_v3(&D_80049A00->d[n].draw);
    if (D_80049A04 && D_80049A08) {
        gfx_begin_draw_lists(&D_80049A00->d[n].ot[0], 0x802);
    }
}
