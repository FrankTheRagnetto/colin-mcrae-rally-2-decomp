/* cam_animate_wipers - In the inside view, sweeps the windscreen wipers back and forth when it rains: slow in light rain, about twice as fast in heavy rain, finishing the last sweep when it stops. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { s32 m[3][3]; Vec t; } Frame;
typedef struct { u8 p0[0x48]; Frame f; } Node;
extern Frame D_800DA868;
extern void *D_800DA8D8[];
extern void *D_800DA8E0[];
extern s16 *D_800DA8E8[];
extern s16 *D_800DA8F0[];
extern u8 D_800DA900[];
extern s16 D_800DA920[];
extern Node *D_800DA9A4[];
extern u8 D_800DA9AC[];
extern s32 D_800DA9BC[];
extern s16 D_800DA9D0[];
extern Node *D_800DA9D4[];
void gfx_set_node_rotation(Node *, void *);
void func_80016300(Frame *, Vec *, s16);
void math_combine_transforms(Frame *, Frame *, Frame *);
s32 rand(void);
u8 gfx_get_falling_weather(s32);
s32 gfx_get_rain_amount(s32);
#define SET(v, a, b, c) ((v)->x = (a), (v)->y = (b), (v)->z = (c))

void cam_animate_wipers(s32 arg0) {
    Vec pos;
    Vec ax;

    gfx_set_node_rotation(D_800DA9A4[arg0], D_800DA8D8[arg0]);
    SET(&ax, D_800DA9A4[arg0]->f.m[0][1], D_800DA9A4[arg0]->f.m[1][1], D_800DA9A4[arg0]->f.m[2][1]);
    if (D_800DA9AC[arg0]) {
        func_80016300(&D_800DA868, &ax, -D_800DA9D0[arg0]);
    } else {
        func_80016300(&D_800DA868, &ax, D_800DA9D0[arg0]);
    }
    SET(&pos, D_800DA9A4[arg0]->f.t.x, D_800DA9A4[arg0]->f.t.y, D_800DA9A4[arg0]->f.t.z);
    SET(&D_800DA9A4[arg0]->f.t, 0, 0, 0);
    math_combine_transforms(&D_800DA9A4[arg0]->f, &D_800DA9A4[arg0]->f, &D_800DA868);
    SET(&D_800DA9A4[arg0]->f.t, pos.x, pos.y, pos.z);
    if (D_800DA9D4[arg0]) {
        gfx_set_node_rotation(D_800DA9D4[arg0], D_800DA8E0[arg0]);
        SET(&ax, D_800DA9D4[arg0]->f.m[0][1], D_800DA9D4[arg0]->f.m[1][1], D_800DA9D4[arg0]->f.m[2][1]);
        if (D_800DA9AC[arg0]) {
            func_80016300(&D_800DA868, &ax, -D_800DA9D0[arg0] * *D_800DA8F0[arg0] / *D_800DA8E8[arg0]);
        } else {
            func_80016300(&D_800DA868, &ax, D_800DA9D0[arg0] * *D_800DA8F0[arg0] / *D_800DA8E8[arg0]);
        }
        SET(&pos, D_800DA9D4[arg0]->f.t.x, D_800DA9D4[arg0]->f.t.y, D_800DA9D4[arg0]->f.t.z);
        SET(&D_800DA9D4[arg0]->f.t, 0, 0, 0);
        math_combine_transforms(&D_800DA9D4[arg0]->f, &D_800DA9D4[arg0]->f, &D_800DA868);
        SET(&D_800DA9D4[arg0]->f.t, pos.x, pos.y, pos.z);
    }
    if (gfx_get_falling_weather(arg0) == 1) {
        if (gfx_get_rain_amount(arg0) >= 0x3334 && D_800DA9BC[arg0] == 0) {
            D_800DA9BC[arg0] = 2;
            D_800DA920[arg0] = rand() % 11 + 45;
        }
        if (gfx_get_rain_amount(arg0) > 0x8000 && D_800DA9BC[arg0] == 2) {
            D_800DA9BC[arg0] = 3;
            D_800DA920[arg0] = rand() % 11 + 91;
        }
        if (gfx_get_rain_amount(arg0) < 0x1999 && D_800DA9BC[arg0] == 2) {
            D_800DA9BC[arg0] = 1;
        }
        if (gfx_get_rain_amount(arg0) < 0x6666 && D_800DA9BC[arg0] == 3) {
            D_800DA9BC[arg0] = 2;
            D_800DA920[arg0] = rand() % 11 + 45;
        }
    } else {
        D_800DA9BC[arg0] = 0;
    }
    if (D_800DA9BC[arg0]) {
        if (D_800DA900[arg0]) {
            D_800DA9D0[arg0] += D_800DA920[arg0];
            if (D_800DA9D0[arg0] > *D_800DA8E8[arg0]) {
                D_800DA900[arg0] = 0;
                D_800DA9D0[arg0] = *D_800DA8E8[arg0];
            }
        } else {
            D_800DA9D0[arg0] -= D_800DA920[arg0];
            if (D_800DA9D0[arg0] < 0) {
                D_800DA900[arg0] = 1;
                if (D_800DA9BC[arg0] == 1) D_800DA9BC[arg0] = 0;
                D_800DA9D0[arg0] = 0;
            }
        }
    }
}
