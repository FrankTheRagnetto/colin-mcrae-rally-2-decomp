/* gfx_group_sky_dome_corners - Sorts the corners of the sky dome into rings of equal height, with the point where the sun sits kept apart, so the sky's colours and lower edge can be changed quickly. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { s16 x, y, z, w; } Vtx;
typedef struct { u8 p0[8]; Vtx *v; } Mesh;
typedef struct { s32 e[3]; u32 idx; } Face;
typedef struct { u8 p0[0x10]; s32 on; Mesh *mesh; Face *face; } Head;
extern s32 D_800D6A34;
extern Mesh *D_800D6A38;
extern Face *D_800D6A3C;
extern s32 D_800D6A44;
extern Vec D_800D6A4C;
extern s32 D_800D8F10;
extern s32 *D_800D8F14;
extern s32 ***D_800D8F18;
extern s32 **D_800D8F1C;
extern u16 **D_800D8F20;
extern u16 *D_800D8F24;
extern u16 D_800D8F28;
extern u16 D_800D8F2A;
void func_8005BDE0(void);
void *sys_alloc_memory(s32);
void sys_register_cleanup(void (*)(void), s32);
#define ABS(x) ((x) < 0 ? -(x) : (x))

static __inline__ s32 Abs(s32 d) { if (d < 0) d = -d; return d; }
static __inline__ s32 Near(s32 a, s32 b) { s32 d = a - b; if (d < 0) d = -d; return d < 0x28F; }
static __inline__ s32 Dist(s32 y, s32 k) { s32 d = y - D_800D8F14[k]; if (d < 0) d = -d; return d; }
static __inline__ s32 Dist2(s32 i, s32 k) { s32 d = (D_800D6A38->v[i].y << 11) - D_800D8F14[k]; if (d < 0) d = -d; return d; }
static __inline__ s32 Close(s32 i, s32 k) { return Abs((D_800D6A38->v[i].y << 11) - D_800D8F14[k]) < 0x28F; }
static __inline__ s32 Find(s32 y) { s32 f = -1; s32 k, d; for (k = 0; k < D_800D8F2A; k++) { d = y - D_800D8F14[k]; if (d < 0) d = -d; if (d < 0x28F) { f = k; k = D_800D8F2A; } } return f; }
static __inline__ s32 Find2(s32 y, s32 n) { s32 f = -1; s32 k, d; for (k = 0; k < D_800D8F2A; k++) { d = y - D_800D8F14[k]; if (d < 0) d = -d; if (d < 0x28F) { f = k; k = D_800D8F2A; } } return f; }
static __inline__ s32 Cnt(void) { return D_800D8F2A; }
static inline s32 zNear(s32 a, s32 b) { s32 d = a - b; if (d < 0) d = -d; return d < 0x28F; }
static inline s32 zAbs2(s32 a) { return __builtin_abs(a); }
static inline s32 zFind(s32 y) { s32 k, f = -1; for (k = 0; k < D_800D8F2A; k++) { if (zAbs2(y - D_800D8F14[k]) < 0x28F) { f = k; k = D_800D8F2A; } } return f; }
static inline s32 zFind2(s32 y, s32 *t) { s32 k, f = -1; for (k = 0; k < D_800D8F2A; k++) { if (zAbs2(y - t[k]) < 0x28F) { f = k; k = D_800D8F2A; } } return f; }
static inline s32 zFind3(s32 y) { s32 k, f = -1; s32 d; for (k = 0; k < D_800D8F2A; k++) { d = y - D_800D8F14[k]; if (d < 0) d = -d; if (d < 0x28F) { f = k; k = D_800D8F2A; } } return f; }
void gfx_group_sky_dome_corners(void) {
    u16 n[20];
    s32 ys[20];
    s32 cnt = 0;
    u16 same = 0;
    s32 i, j, k, idx, f, y, base, d; Face *q;
    s32 *p; s32 tt; s32 *tp;

    D_800D8F14 = 0;
    D_800D8F18 = 0;
    D_800D8F20 = 0;
    D_800D8F1C = 0;
    for (j = 0; j < 20; j++) n[j] = 0;
    if (D_800D6A34) {
        for (i = 0; i < D_800D6A44; i++) {
            for (j = 0; j < 3; j++) {
                switch (j) {
                case 0:
                default:
                    idx = D_800D6A3C[i].idx & 0x3FF;
                    break;
                case 1:
                    idx = (D_800D6A3C[i].idx >> 10) & 0x3FF;
                    break;
                case 2:
                    idx = (D_800D6A3C[i].idx >> 20) & 0x3FF;
                    break;
                }
                if (D_800D6A38->v[idx].y << 11 == D_800D6A4C.y && D_800D6A38->v[idx].x << 11 == D_800D6A4C.x && D_800D6A38->v[idx].z << 11 == D_800D6A4C.z) {
                    same++;
                    base = D_800D6A38->v[idx].y << 11;
                } else {
                    f = -1;
                    y = D_800D6A38->v[idx].y << 11;
                    for (k = 0; k < cnt; k++) {
                        d = y - ys[k];
 if (d < 0) d = -d;
 if (d < 0x28F) {
                            f = k;
                            k = cnt;
                        }
                    }
                    if (f >= 0) {
                        n[f]++;
                    } else {
                        ys[cnt] = y;
                        n[cnt]++;
                        cnt++;
                    }
                }
            }
        }
        D_800D8F2A = cnt;
        D_800D8F28 = same;
        D_800D8F24 = sys_alloc_memory(D_800D8F2A * 2);
        D_800D8F14 = sys_alloc_memory(D_800D8F2A * 4);
        D_800D8F10 = base;
        for (i = 0; i < D_800D8F2A; i++) {
            D_800D8F24[i] = n[i];
            D_800D8F14[i] = ys[i];
        }
        D_800D8F1C = sys_alloc_memory(D_800D8F28 * 4);
        D_800D8F18 = sys_alloc_memory(D_800D8F2A * 4);
        D_800D8F20 = sys_alloc_memory(D_800D8F2A * 4);
        for (i = 0; i < D_800D8F2A; i++) {
            D_800D8F18[i] = sys_alloc_memory(D_800D8F24[i] * 4);
            D_800D8F20[i] = sys_alloc_memory(D_800D8F24[i] * 2);
        }
        same = 0;
        for (j = 0; j < 20; j++) n[j] = 0;
        for (i = 0; i < D_800D6A44; i++) {
            for (j = 0; j < 3; j++) {
q = &D_800D6A3C[i];
                switch (j) {
                case 0:
                default:
                    p = q->e;
                    idx = q->idx & 0x3FF;
                    break;
                case 1:
                    p = &q->e[1];
                    idx = (q->idx >> 10) & 0x3FF;
                    break;
                case 2:
                    p = &q->e[2];
                    idx = (q->idx >> 20) & 0x3FF;
                    break;
                }
                if (D_800D6A38->v[idx].y << 11 == D_800D6A4C.y && D_800D6A38->v[idx].x << 11 == D_800D6A4C.x && D_800D6A38->v[idx].z << 11 == D_800D6A4C.z) {
                    D_800D8F1C[same] = p;
                    same++;
                } else {
                    f = -1;
                    y = D_800D6A38->v[idx].y << 11;
for (k = 0; k < D_800D8F2A; k++) { if (__builtin_abs(y - D_800D8F14[k]) < 0x28F) { f = k; k = D_800D8F2A; } }
                    if (f >= 0) {
                        D_800D8F18[f][n[f]] = p;
                        D_800D8F20[f][n[f]] = idx;
                        n[f]++;
                    }
                }
            }
        }
    }
    sys_register_cleanup(func_8005BDE0, 0);
}
