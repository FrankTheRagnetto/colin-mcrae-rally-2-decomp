/* gfx_set_glow_ground - Tells a glowing lamp what ground is under it and how strongly that ground mirrors it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 pad0[0x1C]; Vec a; Vec b; u8 pad34[0x10]; s32 unk44; } Obj;

void gfx_set_glow_ground(Obj *arg0, Vec *arg1, Vec *arg2, s32 arg3) {
    if (arg0 != NULL) {
        arg0->a = *arg1;
        arg0->b = *arg2;
        arg0->unk44 = arg3;
    }
}
