/* car_get_body_point - Gives the present position of one point of a car's bodywork, dents included, so that lamps can move with the metal they are fixed to. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s16 x, y, z; u8 pad6[6]; } Vert;
typedef struct { s32 unk0[2]; Vert *unk8; } Mesh;
typedef struct { Mesh *unk0[1]; } MeshSet;
typedef struct { s32 x, y, z; } Vec;

void car_get_body_point(MeshSet *arg0, s32 arg1, s32 arg2, Vec *arg3) {
    arg3->x = arg0->unk0[arg1]->unk8[arg2].x << 0xB;
    arg3->y = arg0->unk0[arg1]->unk8[arg2].y << 0xB;
    arg3->z = arg0->unk0[arg1]->unk8[arg2].z << 0xB;
}
