/* trk_get_ground_shade - Tells how dark the shadow is on one triangle of the ground, so cars, dust and splashes can be darkened to match. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad[0xA]; u16 a; u8 pad2[4]; } S;
extern S *D_80058374;
s32 trk_get_ground_shade(s16 i) { if (i != -1) { return D_80058374[i].a & 0xF800;} return 0; }
