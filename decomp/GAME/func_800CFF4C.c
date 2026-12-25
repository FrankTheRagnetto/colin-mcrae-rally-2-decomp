/* gfx_draw_skid_marks - Draws the first car's tyre marks as strips on the ground, with the picture and colour that suit the surface, joining several pieces into one where it can. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s32 *tex; union { Col c; s32 w; } u; s32 uv[4]; } Mat;
typedef struct { s16 x, y, z, w; } P2;
typedef struct { s32 f0; s32 f4; P2 l; P2 r; u8 alpha; u32 surf : 4; } Sample;
typedef struct { u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; Col c; } Surf;
typedef struct { s32 x, y, z, w; s32 u, v; } Vtx;
extern Surf D_800D8CE8[];
extern s32 D_800D8D58;
extern s32 *D_800D8D5C;
extern s32 *D_800D8D60;
extern s32 *D_800D8D64;
extern s32 D_800E2D38[][4];
extern Sample D_800E2D58[][4][28];
extern u8 D_800E3998[][4][28];
extern Mat D_800E3A08;
extern Mat D_800E3A20;
extern Mat D_800E3A6C;
void sys_fill_memory(void *, s32, s32);
s32 gfx_set_triangle_depth_offset(s32);
void gfx_queue_world_triangle_packed(P2 *, P2 *, P2 *, Mat *);
void gfx_queue_triangle_like_last(P2 *, P2 *, P2 *);

void gfx_draw_skid_marks(s32 arg0) {
    Col c0;
    Col c1;
    Vtx v[4];
    s32 j, i, n, a, b, k, m, p, q;
    u8 same;
    u8 first;
    Sample *A, *B;
    P2 *al, *ar, *bl, *br;
    s32 *tex;

    sys_fill_memory(&c0, 0, 4);
    c0.a = 0x19;
    sys_fill_memory(&c1, 0, 4);
    c1.a = 0x19;
    first = 1;
    if (arg0 < 1) {
        gfx_set_triangle_depth_offset(0x20);
        v[0].u = 0;
        v[0].v = 0;
        v[1].u = 0x10000;
        v[1].v = 0;
        v[3].u = 0x10000;
        v[3].v = 0x10000;
        v[2].u = 0;
        v[2].v = 0x10000;
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 28; i += n) {
                n = D_800D8D58;
                same = 0;
                while (n >= 2 && !same) {
                    m = D_800E2D38[arg0][j];
                    k = i - 28;
                    m = m - k;
                    a = m % 28;
                    n--;
                    if (D_800E3998[arg0][j][a]) {
                        m = n - 28;
                        m = a - m;
                        b = m % 28;
                        if (D_800E3998[arg0][j][b]) {
                            B = &D_800E2D58[arg0][j][b];
                            A = &D_800E2D58[arg0][j][a];
                            same = A->f4 == B->f4 + n;
                            if (same == 1) {
                                al = &A->l;
                                ar = &A->r;
                                bl = &B->l;
                                br = &B->r;
                                p = A->alpha;
                                q = B->alpha;
                                if ((p >= 2 || q >= 2) && (bl->x != br->x || bl->y != br->y)) {
                                    if (D_800D8CE8[A->surf].b2) {
                                        if (D_800D8CE8[A->surf].b3) {
                                            tex = D_800D8D60;
                                            D_800E3A20.u.c.a = 1;
                                        } else {
                                            tex = D_800D8D64;
                                            D_800E3A20.u.c.a = 2;
                                        }
                                    } else {
                                        tex = D_800D8D5C;
                                    }
                                    D_800E3A20.tex = tex;
                                    D_800E3A20.u.c = D_800D8CE8[A->surf].c;
if (D_800D8CE8[A->surf].b3) D_800E3A20.u.c.a = 1; else D_800E3A20.u.c.a = 2; D_800E3A20.u.c.a = 1; D_800E3A6C.tex = tex;
                                    D_800E3A6C.u.c = D_800E3A20.u.c;
                                    if (D_800E3A20.u.w != D_800E3A08.u.w || D_800E3A20.tex != D_800E3A08.tex || first) {
                                        first = 0;
                                        D_800E3A08 = D_800E3A20;
                                        gfx_queue_world_triangle_packed(al, ar, bl, &D_800E3A20);
                                    } else {
                                        gfx_queue_triangle_like_last(al, ar, bl);
                                    }
                                    gfx_queue_triangle_like_last(ar, bl, br);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
