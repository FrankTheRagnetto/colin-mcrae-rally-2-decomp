/* gfx_reset_scene_drawing - Puts 3D drawing back to its starting state: picture areas prepared, standard position and light settings, no extra routines registered. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
extern u8 D_80049A5C;
extern s32 D_80049C80;
extern s32 D_80049C84;
extern s32 D_8004B2D0[];
extern s32 D_8004B2F0[];
extern s32 D_8004B360[];
void sys_fill_memory(void *, s32, s32);
void gfx_setup_view_layouts(void);
void gfx_load_object_transform(void *);
void SetColorMatrix(void *);
void gfx_load_lights_for_object(void *, void *);

void gfx_reset_scene_drawing(void) {
    s32 m[12];

    sys_fill_memory(m, 0, 0x30);
    m[0] = 0x10000;
    m[4] = 0x10000;
    m[8] = 0x10000;
    gfx_setup_view_layouts();
    gfx_load_object_transform(D_8004B360);
    SetColorMatrix(D_8004B2D0);
    gfx_load_lights_for_object(D_8004B2F0, m);
    D_80049A5C = 0;
    D_80049C84 = 0;
    D_80049C80 = 0;
}
