/* trk_reset_car_route_progress - Sends a car's place on the route back to its starting point and clears the distance covered. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 a, b, c, d, e; s16 f; } S;
extern s32 D_800E2BE4[];
extern s16 D_800E2BEC[];
extern s16 D_800E2BF0[];
extern s32 D_800E2BF4[];
extern S D_800E2C00[];
void trk_reset_car_route_progress(s32 arg0) {
    S *p = &D_800E2C00[arg0];
    p->c = 0;
    p->f = 0;
    p->d = 0;
    p->a = p->b;
    if (arg0 < 2) {
        D_800E2BF4[arg0] = 0;
        D_800E2BE4[arg0] = 0;
        D_800E2BEC[arg0] = 0;
        D_800E2BF0[arg0] = 0;
    }
}
