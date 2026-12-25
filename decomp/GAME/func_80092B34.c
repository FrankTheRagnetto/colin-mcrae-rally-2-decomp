/* gfx_set_impact_particle_textures - Prepares the two small triangles used for the bits thrown out by a crash (streaks and chips), giving each its picture and stretching the picture over it. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { u8 pad0[0x20]; s16 w; s16 h; } Image;
typedef struct { Image *image; u8 pad4[0xC]; u8 u0, v0, u1, v1, u2, v2; } Tri;
extern Tri D_800DB3D0;
extern Tri D_800DB3E8;

void gfx_set_impact_particle_textures(Image *arg0, Image *arg1) {
    D_800DB3E8.image = arg0;
    D_800DB3E8.u0 = arg0->w / 2;
    D_800DB3E8.v0 = 0;
    D_800DB3E8.u1 = arg0->w - 1;
    D_800DB3E8.v1 = arg0->h - 1;
    D_800DB3E8.u2 = 0;
    D_800DB3E8.v2 = arg0->h - 1;
    D_800DB3D0.image = arg1;
    D_800DB3D0.u0 = 0;
    D_800DB3D0.v0 = 0;
    D_800DB3D0.u1 = arg1->w - 1;
    D_800DB3D0.v1 = arg1->h - 1;
    D_800DB3D0.u2 = 0;
    D_800DB3D0.v2 = arg1->h - 1;
}
