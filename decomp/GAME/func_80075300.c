/* car_is_clear_of_wall_height - Tells whether a car passes completely over or under a wall, so it cannot hit it. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 v; s32 a, b; } Tri;
typedef struct { u8 p0[0x248]; Tri t[8]; } W;
extern W *D_800DA5B8;
extern s32 D_800DA610;
extern s32 D_800DA61C[];

s32 car_is_clear_of_wall_height(void) {
    s32 i;
    s32 ret = 1;

    if (D_800DA610 > D_800DA61C[1]) {
        for (i = 0; i < 8; i++) {
            if (D_800DA5B8->t[i].v < D_800DA610 && D_800DA61C[1] < D_800DA5B8->t[i].v) {
                ret = 0;
                break;
            }
        }
    } else {
        for (i = 0; i < 8; i++) {
            if (D_800DA610 < D_800DA5B8->t[i].v && D_800DA5B8->t[i].v < D_800DA61C[1]) {
                ret = 0;
                break;
            }
        }
    }
    return ret;
}
