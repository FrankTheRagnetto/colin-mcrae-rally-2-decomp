/* cam_free_all - Shuts the race cameras down when the race ends and puts their settings back to standard. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 u0, u4; u8 p[0x4C]; } A;
extern u8 D_800DAA40[];
extern s32 D_800DAC4C[];
extern s32 D_800DACB4[];
extern s32 D_800DACBC[];
extern s32 D_800DACCC[];
extern u8 D_800DACD4[];
extern u8 D_800DACE0[];
extern A D_800DACE4[];
extern s32 D_800DAD94[];
void gfx_free_scene_node(s32);
void cam_reset_custom_view(u8);

s32 cam_free_all(void) {
    u8 i;

    for (i = 0; i < 2; i++) {
        if (D_800DAD94[i] != 0) {
            gfx_free_scene_node(D_800DAD94[i]);
            D_800DAD94[i] = 0;
        }
        D_800DACE4[i].u4 = 0;
        D_800DACCC[i] = 0xFFFF0000;
        D_800DACD4[i] = 0;
        D_800DAA40[i] = 0;
        D_800DACE0[i] = 0;
        D_800DACBC[i] = 0;
        D_800DACB4[i] = 0x960000;
        D_800DAC4C[i] = 0;
        cam_reset_custom_view(i);
    }
    return 1;
}
