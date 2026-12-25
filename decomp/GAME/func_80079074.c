/* cam_animate_steering_and_hand - In the inside view, turns the steering wheel with the front wheels and moves the driver's hand to the gear lever and back when the gear changes or the handbrake is pulled. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V;
typedef struct { s32 m[9]; s32 t[3]; } M;
typedef struct { u8 p[0x48]; M m; } Obj;
typedef struct { u8 p0[0x1B5]; u8 hit; u8 p1[0xAB0 - 0x1B6]; s16 steer; u8 p2[0xE]; s8 gear; } Car;
extern s32 D_800D6E44[];
extern V D_800DA778;
extern V D_800DA788;
extern V D_800DA798;
extern M D_800DA7A8;
extern M D_800DA7D8;
extern M D_800DA808;
extern M D_800DA838;
extern u8 D_800DA904[];
extern Obj *D_800DA954[];
extern Obj *D_800DA964[];
extern s32 D_800DA990[];
extern u8 D_800DA9B0[];
extern Obj *D_800DA9B4[];
extern Obj *D_800DA9C4[];
extern void *D_800DA9DC[];
extern Car *D_800DE5D0[];
void sys_fill_memory(void *, s32, s32);
void gfx_set_node_rotation(Obj *, void *);
void func_80016300(M *, V *, s16);
void math_combine_transforms(M *, M *, M *);
s32 math_div_fixed(s32, s32);
s32 math_mul_fixed(s32, s32);
void math_blend_transforms(M *, M *, M *, s32, s32, s32, s32);

void cam_animate_steering_and_hand(s32 arg0) {
    u8 buf[8];
    Car *car;
    s16 ang;
    s32 k, n;

    sys_fill_memory(buf, 0, 8);
    car = D_800DE5D0[arg0];
    ang = -car->steer;
    gfx_set_node_rotation(D_800DA964[arg0], D_800DA9DC[arg0]);
    D_800DA798.x = D_800DA964[arg0]->m.m[0];
    D_800DA798.y = D_800DA964[arg0]->m.m[3];
    D_800DA798.z = D_800DA964[arg0]->m.m[6];
    func_80016300(&D_800DA7D8, &D_800DA798, ang);
    D_800DA778.x = D_800DA964[arg0]->m.t[0];
    D_800DA778.y = D_800DA964[arg0]->m.t[1];
    D_800DA778.z = D_800DA964[arg0]->m.t[2];
    D_800DA964[arg0]->m.t[0] = 0;
    D_800DA964[arg0]->m.t[1] = 0;
    D_800DA964[arg0]->m.t[2] = 0;
    math_combine_transforms(&D_800DA964[arg0]->m, &D_800DA964[arg0]->m, &D_800DA7D8);
    D_800DA964[arg0]->m.t[0] = D_800DA778.x;
    D_800DA964[arg0]->m.t[1] = D_800DA778.y;
    D_800DA964[arg0]->m.t[2] = D_800DA778.z;
    k = 0;
    gfx_set_node_rotation(D_800DA954[arg0], D_800DA9DC[arg0]);
    D_800DA788.x = D_800DA954[arg0]->m.t[0];
    D_800DA788.y = D_800DA954[arg0]->m.t[1];
    D_800DA788.z = D_800DA954[arg0]->m.t[2];
    math_combine_transforms(&D_800DA7A8, &D_800DA954[arg0]->m, &D_800DA7D8);
    D_800DA808 = D_800DA7A8;
    D_800DA808.t[0] += D_800DA778.x;
    D_800DA808.t[1] += D_800DA778.y;
    D_800DA808.t[2] += D_800DA778.z;
    D_800DA838 = D_800DA9B4[arg0]->m;
    if (D_800DA990[arg0] == 1) {
        k = 0;
        if (D_800DA904[arg0] != car->gear || car->hit) {
            D_800DA904[arg0] = car->gear;
            D_800DA990[arg0] = 2;
            D_800DA9B0[arg0] = 0;
        }
    }
    if (D_800DA990[arg0] == 2) {
        k = math_div_fixed(D_800DA9B0[arg0] << 16, 0x70000);
        D_800DA904[arg0] = car->gear;
        D_800DA9B0[arg0]++;
        if (D_800DA9B0[arg0] >= 8) {
            D_800DA990[arg0] = 3;
            D_800DA9B0[arg0] = 0;
        }
    }
    if (D_800DA990[arg0] == 3) {
        k = 0x10000;
        D_800DA9B0[arg0]++;
        if (D_800DA904[arg0] != car->gear || car->hit) {
            D_800DA9B0[arg0] = 0;
            D_800DA904[arg0] = car->gear;
        }
        if (D_800DA9B0[arg0] >= 4) {
            D_800DA990[arg0] = 4;
            D_800DA9B0[arg0] = 0;
        }
    }
    if (D_800DA990[arg0] == 4) {
        k = 0x10000 - math_div_fixed(D_800DA9B0[arg0] << 16, 0x70000);
        if (D_800DA904[arg0] != car->gear || car->hit) {
            D_800DA904[arg0] = car->gear;
            D_800DA9B0[arg0] = 7 - D_800DA9B0[arg0];
            D_800DA990[arg0] = 2;
        } else {
            D_800DA9B0[arg0]++;
            if (D_800DA9B0[arg0] >= 8) {
                k = 0;
                D_800DA990[arg0] = 1;
                D_800DA9B0[arg0] = 0;
            }
        }
    }
    n = math_mul_fixed(0xC0000, k) >> 16;
    math_blend_transforms(&D_800DA9C4[arg0]->m, &D_800DA808, &D_800DA838, 0, 0, D_800D6E44[n], 1);
}
