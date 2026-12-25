/* trk_compute_route_direction - Works out which way the road runs at a point of the route, averaging the stretch before and the one after, and remembers the last three answers. */
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { s32 x, z, w; } P;
extern P *D_800E2BA4;
extern u32 D_800E2BAC;
extern V D_800E2BB4[];
extern s16 D_800E2BDC[];
extern s16 D_800E2BE2;
void math_divide_vector(V *, V *, s32);
s32 math_vector_length(V *);

void trk_compute_route_direction(V *arg0, s32 arg1) {
    P *p[3];
    V d, sum;
    u8 prev = 0, next = 0;
    s32 found = -1;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (arg1 == D_800E2BDC[i]) {
            found = i;
            i = 3;
        }
    }
    if (found >= 0) {
        *arg0 = D_800E2BB4[found];
        return;
    }
    p[0] = &D_800E2BA4[arg1];
    if (arg1 > 0) {
        prev = 1;
        p[1] = &D_800E2BA4[arg1 - 1];
    }
    if (arg1 < D_800E2BAC - 1) {
        next = 1;
        p[2] = &D_800E2BA4[arg1 + 1];
    }
    sum.x = 0;
    sum.y = 0;
    sum.z = 0;
    if (prev) {
        d.x = p[0]->x - p[1]->x;
        d.y = 0;
        d.z = p[0]->z - p[1]->z;
        math_divide_vector(&d, &d, math_vector_length(&d));
        sum.x += d.x;
        sum.z += d.z;
    }
    if (next) {
        d.x = p[2]->x - p[0]->x;
        d.y = 0;
        d.z = p[2]->z - p[0]->z;
        math_divide_vector(&d, &d, math_vector_length(&d));
        sum.x += d.x;
        sum.z += d.z;
    }
    math_divide_vector(&sum, &sum, math_vector_length(&sum));
    D_800E2BB4[D_800E2BE2] = sum;
    D_800E2BDC[D_800E2BE2] = arg1;
    D_800E2BE2++;
    if (D_800E2BE2 >= 3) {
        D_800E2BE2 -= 3;
    }
    *arg0 = sum;
}
