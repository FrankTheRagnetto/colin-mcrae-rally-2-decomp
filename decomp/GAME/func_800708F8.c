/* car_place_loose_panel - Puts a loose body panel in its place for this moment: turned about its hinge and moved along by its own flying speed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 x, y, z; } V;
typedef struct { s32 u0, u4; u8 p[0x14]; V v1C; u8 q[0xC]; V v34, v40; } G;
extern s32 D_800D6EC0;
extern G *D_800DA548;
void math_scale_vector(V *, V *, s32);
void math_rotate_vector(V *, V *, s32);
void func_8002E2A8(V *, s32);

void car_place_loose_panel(void) {
    V v;

    math_scale_vector(&v, &D_800DA548->v34, D_800D6EC0);
    D_800DA548->v40.x += v.x;
    D_800DA548->v40.y += v.y;
    D_800DA548->v40.z += v.z;
    math_rotate_vector(&v, &D_800DA548->v1C, D_800DA548->u4);
    v.x = D_800DA548->v1C.x - v.x;
    v.y = D_800DA548->v1C.y - v.y;
    v.z = D_800DA548->v1C.z - v.z;
    v.x += D_800DA548->v40.x;
    v.y += D_800DA548->v40.y;
    v.z += D_800DA548->v40.z;
    func_8002E2A8(&v, D_800DA548->u4);
}
