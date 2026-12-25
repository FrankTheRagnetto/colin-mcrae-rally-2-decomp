/* cam_update_on_car_view - Every tick, turns an on-car camera towards the car's direction with a slight delay (backward for the look-behind view), then puts it at its spot on the car. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 x, y, z; } V;
typedef struct { s32 m[9]; V t; } M;
typedef struct { u8 id; u8 pad[7]; M m; } Cam;
extern s32 D_800D6EC0;
extern u8 D_800DA680[];
s32 math_mul_fixed(s32, s32);
void math_blend_transforms(M *, M *, M *, s32, s32, s32, s32);
void math_pitch_transform(M *, s32);
void cam_place_on_car(Cam *, M *);

void cam_update_on_car_view(Cam *arg0, M *arg1, u8 arg2) {
    M m;
    s32 k;

    m = *arg1;
    if (D_800DA680[arg0->id] == 2) {
        m.m[0] = arg1->m[2];
        m.m[3] = arg1->m[5];
        m.m[6] = arg1->m[8];
        m.m[2] = -arg1->m[0];
        m.m[5] = -arg1->m[3];
        m.m[8] = -arg1->m[6];
    } else {
        m.m[0] = -arg1->m[2];
        m.m[3] = -arg1->m[5];
        m.m[6] = -arg1->m[8];
        m.m[2] = arg1->m[0];
        m.m[5] = arg1->m[3];
        m.m[8] = arg1->m[6];
    }
    math_pitch_transform(&m, D_800DA680[arg0->id] == 0 ? 0x71 : 0);
    math_blend_transforms(&arg0->m, &arg0->m, &m, 0x10000, arg2 ? 0x10000 : math_mul_fixed(0x4CCC, D_800D6EC0), 0x10000, 0);
    cam_place_on_car(arg0, arg1);
}
