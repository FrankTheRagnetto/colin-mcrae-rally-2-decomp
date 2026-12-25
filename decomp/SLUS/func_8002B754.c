/* gfx_setup_view_layouts - Prepares the five possible picture areas: full screen, top and bottom halves, left and right halves, each with its own drawing limits and depth list for both picture buffers. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { s32 m[12]; } M;
typedef struct { u32 tag, code[2]; } DR;
typedef struct { M m; DR area[2]; DR ofs[2]; RECT clip[2]; s16 pos[2][2]; u32 *ot[2]; s32 shift; s32 p84[2]; s32 sx, sy; s32 p94; } View;
typedef struct { u8 b[0x5C]; } DRAW;
typedef struct { u8 b[0x14]; } DISP;
typedef struct { DRAW draw; DISP disp; u32 ot[0x802]; u32 end; } DB;
typedef struct { u16 a; u16 cur; s16 w, h; u8 p[0x58]; DB d[2]; } Env;
extern Env *D_80049A00;
extern M D_80049CF8;
extern View D_80056BB0[];
void gfx_set_view_scale(void);
void gfx_set_view_window(View *, RECT *);
void SetDrawArea_v3(DR *, RECT *);
void SetDrawOffset_v3(DR *, s16 *);

static __inline__ s32 cols(s32 n) {
    switch (n) {
    case 0:
    case 1:
    case 2:
        return 1;
    }
    return 2;
}

static __inline__ s32 rows(s32 n) {
    switch (n) {
    case 0:
    case 3:
    case 4:
        return 1;
    }
    return 2;
}

void gfx_setup_view_layouts(void) {
    RECT r;
    s32 sw, sh, w, h, x, y, n, nx, ny;

    sw = D_80049A00->w;
    sh = D_80049A00->h;
    n = 0;
    gfx_set_view_scale();
    while (n < 5) {
        nx = cols(n);
        ny = rows(n);
        w = sw / nx;
        h = sh / ny;
        for (y = 0; y < ny; y++) {
            for (x = 0; x < nx; x++) {
                r.x = x * w;
                r.y = y * h;
                r.w = w;
                r.h = h;
                gfx_set_view_window(&D_80056BB0[n], &r);
                SetDrawArea_v3(&D_80056BB0[n].area[0], &D_80056BB0[n].clip[0]);
                SetDrawArea_v3(&D_80056BB0[n].area[1], &D_80056BB0[n].clip[1]);
                SetDrawOffset_v3(&D_80056BB0[n].ofs[0], D_80056BB0[n].pos[0]);
                SetDrawOffset_v3(&D_80056BB0[n].ofs[1], D_80056BB0[n].pos[1]);
                D_80056BB0[n].shift = 13 - (nx + ny);
                D_80056BB0[n].ot[0] = &D_80049A00->d[0].ot[((y * nx + x) << D_80056BB0[n].shift) + 1];
                D_80056BB0[n].ot[1] = &D_80049A00->d[1].ot[((y * nx + x) << D_80056BB0[n].shift) + 1];
                D_80056BB0[n].m = D_80049CF8;
                D_80056BB0[n].sx = D_80049CF8.m[0];
                D_80056BB0[n].sy = D_80049CF8.m[4];
                n++;
            }
        }
    }
}
