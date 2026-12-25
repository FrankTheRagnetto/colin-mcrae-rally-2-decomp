/* trk_find_ground_triangle - Searches the stage's ground map for the triangle under a point; where roads overlap it takes the one closest in height. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { s16 n; u16 idx; } Cell;
typedef struct { s32 x, z; } P2;
typedef struct { V3 v[3]; } Tri;
extern s16 *D_800DE3EC;
extern Cell *D_800DE3FC[];
extern s16 *D_800DE410;
extern s16 *D_800DE414;
extern P2 *D_800DE418;
u8 trk_get_ground_triangle(Tri *, s16);
u8 trk_is_point_in_triangle(V3 *, s16, Tri *);

static inline s32 find(V3 *pos, u16 *out, s32 y, Cell *cell) {
    Tri tri;
    s32 bestd, best, i, avg, diff;
    s16 n;
    s16 *list;
    s32 ret;
    u8 first = 1;

    bestd = 0;
    best = 0;
    n = cell->n;
    list = D_800DE3EC + cell->idx;
    for (i = 0; i < n; i++) {
        if (trk_get_ground_triangle(&tri, list[i]) && trk_is_point_in_triangle(pos, list[i], &tri)) {
            avg = (tri.v[0].y + tri.v[1].y + tri.v[2].y) / 3;
            diff = y - avg;
            if (diff < 0) diff = avg - y;
            if (first) {
                bestd = diff;
                best = i;
                first = 0;
            } else if (diff < bestd) {
                bestd = diff;
                best = i;
            }
        }
    }
    if (!first) {
        *out = list[best];
        return 1;
    }
    return 0;
}

s32 trk_find_ground_triangle(V3 *pos, u16 *out, s32 y) {
    P2 d;
    s16 cx, cz;
    s16 shift = 0x18;
    s32 mask = 0xFFFFFF;
    s16 level = 0;
    u16 idx;
    s32 r;

    d.x = pos->x - D_800DE418->x;
    d.z = pos->z - D_800DE418->z;
    cx = d.x >> 24;
    cz = d.z >> 24;
    idx = cx + cz * *D_800DE410;
    if (cx >= 0 && cx < *D_800DE410 && cz >= 0 && cz < *D_800DE414) {
    while (D_800DE3FC[level][idx].n == -1) {
        if (level >= 5) return 0;
        shift -= 2;
        d.x &= mask;
        d.z &= mask;
        cx = d.x >> shift;
        cz = d.z >> shift;
        idx = D_800DE3FC[level][idx].idx;
        idx += cx + cz * 4;
        level++;
        mask >>= 2;
    }
    r = find(pos, out, y, &D_800DE3FC[level][idx]);
    } else return 0;
    return r;
}
