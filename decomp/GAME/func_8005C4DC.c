/* gfx_measure_sky_dome - Measures the lowest and highest points of the sky dome and finds the sun's place in it: the corner shared by the most triangles, the very top excluded. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { s16 x, y, z, pad; } SV;
typedef struct { s32 w[3]; u32 w3; } Tri;
typedef struct { u16 n; u16 pad; Tri *t; SV *v; } Q;
typedef struct { u8 pad[0x10]; Q q; } Hdr;
extern Hdr *D_800D6A34;
extern Q *D_800D6A38;
extern Tri *D_800D6A3C;
extern SV *D_800D6A40;
extern s32 D_800D6A44;
extern s32 D_800D6A48;
extern Vec D_800D6A4C;
extern s32 D_800D6A6C;
extern s32 D_800D6A70;
extern s32 D_800D6A74;
s32 *sys_alloc_memory(s32);
s32 math_reciprocal_fixed(s32);
void sys_free_memory(s32 *);
void gfx_group_sky_dome_corners(void);



void gfx_measure_sky_dome(Hdr *arg0) {
    s32 i, j, max, n, best, y, i1;
    s32 *cnt;

{ Q *q = &arg0->q; i = 0; i1 = 0; D_800D6A34 = arg0; D_800D6A38 = q; { Tri *t; u16 nn; D_800D6A3C = q->t; D_800D6A40 = q->v; D_800D6A44 = q->n; { Tri *tx = q->t; u16 nx = q->n; t = tx; nn = nx; }  if (nn) { do { s32 a = t->w3 & 0x3FF, b = (t->w3 >> 10) & 0x3FF, c = (t->w3 >> 20) & 0x3FF; if (i < a) i = a; if (i < b) i = b; if (i < c) i = c;  i1++; t++; } while (i1 < nn); } }  }
    D_800D6A48 = i + 1;
    cnt = sys_alloc_memory(D_800D6A48);
    for (i = 0; i < D_800D6A48; i++) {
        cnt[i] = 0;
    }
    D_800D6A6C = D_800D6A70 = D_800D6A38->v->y << 11;
    for (i = 0; i < D_800D6A44; i++) {
        for (j = 0; j < 3; j++) {
            switch (j) {
            case 0:
            default:
                n = D_800D6A3C[i].w3 & 0x3FF;
                break;
            case 1:
                n = (D_800D6A3C[i].w3 >> 10) & 0x3FF;
                break;
            case 2:
                n = (D_800D6A3C[i].w3 >> 20) & 0x3FF;
                break;
            }
            cnt[n]++;
            y = D_800D6A38->v[n].y << 11;
            if (D_800D6A70 < y) {
                D_800D6A70 = y;
            } else if (y < D_800D6A6C) {
                D_800D6A6C = y;
            }
        }
    }
    if (D_800D6A6C != D_800D6A70) {
        D_800D6A74 = math_reciprocal_fixed(D_800D6A70 - D_800D6A6C);
    }
    max = 0; for (i = best = 0; i < D_800D6A48; i++) { if (best < cnt[i] && (D_800D6A38->v[i].y << 11) < D_800D6A70) { best = cnt[i]; max = i; } }
    D_800D6A4C.x = D_800D6A38->v[max].x << 11;
    D_800D6A4C.y = D_800D6A38->v[max].y << 11;
    D_800D6A4C.z = D_800D6A38->v[max].z << 11;
    sys_free_memory(cnt);
    gfx_group_sky_dome_corners();
}
