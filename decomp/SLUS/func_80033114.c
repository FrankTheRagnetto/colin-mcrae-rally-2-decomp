/* trk_find_square_and_neighbours - Finds which map square a car is on and, when it is close to an edge, also names the up to three squares next to it, so the game checks collisions there too. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 x, z; } Org;
typedef struct { s32 x, z; s32 pad[5]; } Cell;
extern Cell *D_8005837C;
extern Org D_800583C0;
extern s32 D_800584D4;
extern s32 D_800584D8;
extern s32 D_800584DC;

static inline void cell(V3 *p, s32 *c) {
    c[0] = (p->x - (D_800583C0.x - D_800584D8)) / 64 >> 16;
    c[1] = (D_800583C0.z + D_800584D8 - p->z) / 64 >> 16;
}

static inline s16 find(V3 *arg0) {
    s32 c[2];

    cell(arg0, c);
    if (c[0] >= 0 && c[0] < D_800584DC && c[1] >= 0 && c[1] < D_800584D4) {
        return c[0] + c[1] * D_800584DC;
    }
    return -1;
}

s16 trk_find_square_and_neighbours(V3 *arg0, s16 *arg1) {
    V3 p;
    s32 n;
    s16 id, k;
    u8 left, right;

    n = 0;
    left = 0;
    right = 0;
    arg1[0] = -1;
    arg1[1] = -1;
    arg1[2] = -1;
    id = find(arg0);
    if (id >= 0) {
        p.x = D_8005837C[id].x;
        p.y = 0;
        p.z = D_8005837C[id].z;
        if (arg0->x - 0x40000 < p.x - D_800584D8) {
            left = 1;
            arg1[n] = id - 1;
            n++;
        } else if (arg0->x + 0x40000 > p.x + D_800584D8) {
            right = 1;
            arg1[n] = id + 1;
            n++;
        }
        if (arg0->z + 0x40000 > p.z + D_800584D8) {
            arg1[n++] = k = id - D_800584DC;
            if (left) {
                arg1[n] = k - 1;
            } else if (right) {
                arg1[n] = k + 1;
            }
        } else if (arg0->z - 0x40000 < p.z - D_800584D8) {
            arg1[n++] = k = id + D_800584DC;
            if (left) {
                arg1[n] = k - 1;
            } else if (right) {
                arg1[n] = k + 1;
            }
        }
    }
    return id;
}
