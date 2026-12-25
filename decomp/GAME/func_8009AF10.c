/* car_find_crossed_boxes_depth - Handles two collision boxes that cross without a corner of either being inside the other: tries all pairs of sides and finds how deep they overlap. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 pad0[0x2C]; Vec c[8]; } Body;
extern u8 D_800D7038[];
extern u8 D_800DBC08[];
extern u8 D_800DBC0C[];
extern u8 D_800DE02C[];
extern s8 D_800DE030;
extern u8 D_800DE040[];
extern s8 D_800DE044;
extern Vec D_800DE368[];
s32 car_find_box_edges_contact(s32, u8 *, u8 *);
#define ABS(x) ((x) < 0 ? -(x) : (x))

s32 car_find_crossed_boxes_depth(Body *a, Body *b, s32 arg2, s32 *out) {
    u8 k;
    u8 side;
    u8 axis;
    u8 flag;
    u8 vert;
    s32 best;
    s32 d;
    s32 ni;
    s32 i;
    s32 j;

    axis = 0;
    flag = 0;
    best = -0x640000;
    side = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            u8 *pin;
            u8 *pj;
            u8 *pjn;

            D_800DE368[0] = a->c[D_800D7038[i]];
            D_800DE368[1] = a->c[*(pin = &D_800D7038[(ni = i + 1) % 4])];
            D_800DE368[2] = b->c[*(pj = &D_800D7038[j])];
            D_800DE368[3] = b->c[*(pjn = &D_800D7038[(j + 1) % 4])];
            d = car_find_box_edges_contact(arg2, &k, &side);
            if (d != 0x7D000000 && best < d) {
                best = d;
                switch (side) {
                case 0:
                    axis = (__builtin_abs(*pj - *pjn) != 1) * 2;
                    vert = D_800D7038[i];
                    flag = 1;
                    break;
                case 1:
                    axis = (__builtin_abs(*pj - *pjn) != 1) * 2;
                    vert = *pin;
                    flag = 1;
                    break;
                case 2:
                    axis = (__builtin_abs(D_800D7038[i] - *pin) != 1) * 2;
                    vert = *pj;
                    flag = 0;
                    break;
                case 3:
                    axis = (__builtin_abs(D_800D7038[i] - *pin) != 1) * 2;
                    vert = *pjn;
                    flag = 0;
                    break;
                }
            }
        }
    }
    if (best >= 0) {
        if (flag) {
            D_800DBC0C[D_800DE044] = axis;
            D_800DE040[D_800DE044] = vert;
            D_800DE044++;
        } else {
            D_800DBC08[D_800DE030] = axis;
            D_800DE02C[D_800DE030] = vert;
            D_800DE030++;
        }
        *out = best;
        return 1;
    }
    return 0;
}
