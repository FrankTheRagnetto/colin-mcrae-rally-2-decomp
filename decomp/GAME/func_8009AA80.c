/* car_find_box_edges_contact - Given one edge from each of two collision boxes, works out how far one must slide in a given direction before the edges only just touch, and which edge end does it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
extern V3 D_800DE368[];
s32 math_mul_fixed(s32, s32);
s32 math_reciprocal_fixed(s32);
#define ABS(v) ((v) < 0 ? -(v) : (v))

static inline void sub(V3 *d, V3 *a, V3 *b) {
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}
#define SUB(d, m, n) { V3 *a = m; V3 *b = n; d.x = a->x - b->x; d.y = a->y - b->y; d.z = a->z - b->z; }

s32 car_find_box_edges_contact(V3 *dir, s8 *axis, s8 *side) {
    V3 d1, d2;
    s32 ax, az, bx, bz, cx, cz, det, t;
    s32 best = 0x7D000000;

    SUB(d1, &D_800DE368[3], &D_800DE368[2])
    SUB(d2, &D_800DE368[1], &D_800DE368[0])
    ax = D_800DE368[0].x - D_800DE368[2].x;
    az = D_800DE368[2].z - D_800DE368[0].z;
    bx = D_800DE368[1].x - D_800DE368[2].x;
    bz = D_800DE368[2].z - D_800DE368[1].z;
    cx = D_800DE368[0].x - D_800DE368[3].x;
    cz = D_800DE368[3].z - D_800DE368[0].z;
#define MUL math_mul_fixed
#define CR(a, b, c, d) MUL(MUL(a, b) + MUL(c, d), det)
    det = MUL(d2.z, d1.x) - MUL(d2.x, d1.z);
    if (ABS(det) >= 0x290) {
        det = math_reciprocal_fixed(det);
        if ((u32)CR(d2.z, ax, d2.x, az) <= 0x10000 && (u32)CR(d1.z, ax, d1.x, az) <= 0x10000) {
            det = MUL(d1.x, dir->z) - MUL(d1.z, dir->x);
            if (ABS(det) >= 0x290) {
                det = math_reciprocal_fixed(det);
                if ((u32)CR(dir->z, ax, dir->x, az) <= 0x10000) {
                    t = -CR(d1.z, ax, d1.x, az);
                    if (t >= 0 && t < best) {
                        best = t;
                        *axis = 0;
                        *side = 0;
                    }
                }
                if ((u32)CR(dir->z, bx, dir->x, bz) <= 0x10000) {
                    t = -CR(d1.z, bx, d1.x, bz);
                    if (t >= 0 && t < best) {
                        best = t;
                        *axis = 0;
                        *side = 1;
                    }
                }
            }
            det = MUL(d2.z, dir->x) - MUL(d2.x, dir->z);
            if (ABS(det) >= 0x290) {
                det = math_reciprocal_fixed(det);
                if ((u32)CR(dir->z, ax, dir->x, az) <= 0x10000) {
                    t = CR(d2.z, ax, d2.x, az);
                    if (t >= 0 && t < best) {
                        best = t;
                        *axis = 1;
                        *side = 2;
                    }
                }
                if ((u32)CR(dir->z, cx, dir->x, cz) <= 0x10000) {
                    t = CR(d2.z, cx, d2.x, cz);
                    if (t >= 0 && t < best) {
                        best = t;
                        *axis = 1;
                        *side = 3;
                    }
                }
            }
        }
    }
    return best;
}
