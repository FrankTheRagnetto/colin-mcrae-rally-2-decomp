/* gfx_project_setup_point - Finds where a point of the 3D scene falls on the screen, seen from the camera of the set-up screens. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 p[0x60]; s16 x, y, w, h; } CAM;
extern CAM D_80056BB0;
extern s32 D_80075D84;
void math_invert_matrix(void *, void *);
void math_combine_transforms(void *, void *, void *);
void gfx_load_object_transform(void *);
void gfx_project_point(s32 *, s32);

void gfx_project_setup_point(s32 *arg0, s32 arg1) {
    s32 m[12];

    math_invert_matrix(m, (void *)(D_80075D84 + 0x48));
    math_combine_transforms(m, m, &D_80056BB0);
    gfx_load_object_transform(m);
    gfx_project_point(arg0, arg1);
    arg0[0] += D_80056BB0.x + D_80056BB0.w / 2;
    arg0[1] += D_80056BB0.y + D_80056BB0.h / 2;
    arg0[0] <<= 16;
    arg0[1] <<= 16;
}
