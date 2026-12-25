/* car_build_body_outline - Builds a simple 12-point outline of the car (floor, bonnet and boot height, roof) used to place a dent on its surface. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 x, y, z; } V;
typedef struct { u8 p[0x1DC]; s32 f1DC; s32 f1E0; V w[8]; u8 q[0x4D4]; s32 f718, f71C, f720, f724, f728; } C;
typedef struct { u8 p[0x410]; s32 x0, x1, z0, z1; } T;
extern V D_800DB64C[];
void car_build_body_outline(C *arg0, T *arg1) {
    s32 i;
    V *p, *q, *r;
    D_800DB64C[0].x = arg1->x0;
    D_800DB64C[0].y = -arg0->f1DC;
    D_800DB64C[0].z = arg1->z0;
    p = &D_800DB64C[1];
    p->x = arg1->x0;
    p->y = -arg0->f1DC;
    p->z = arg1->z1;
    q = &D_800DB64C[2];
    q->x = arg1->x1;
    q->y = -arg0->f1DC;
    q->z = arg1->z0;
    r = &D_800DB64C[3];
    r->x = arg1->x1;
    r->y = -arg0->f1DC;
    r->z = arg1->z1;
    for (i = 0; i < 4; i++) {
        D_800DB64C[i + 4] = D_800DB64C[i];
        if (i < 2) D_800DB64C[i + 4].y += arg0->f728;
        else D_800DB64C[i + 4].y += arg0->f724;
        D_800DB64C[i + 8] = arg0->w[i + 4];
        if (D_800DB64C[i + 8].x > 0) D_800DB64C[i + 8].x -= arg0->f718;
        else D_800DB64C[i + 8].x += arg0->f71C;
        if (D_800DB64C[i + 8].z > 0) D_800DB64C[i + 8].z -= arg0->f720;
        else D_800DB64C[i + 8].z += arg0->f720;
    }
}
