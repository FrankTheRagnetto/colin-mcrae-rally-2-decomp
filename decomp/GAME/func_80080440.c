/* car_free_models - Removes all the cars' 3D models from the scene and gives back the memory their files took. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 unk0; s32 unk4; s32 unk8; s32 unkC; } E;
extern s32 D_800D6E88;
extern E D_800DAF58[];
extern s32 D_800DB018[];

s32 car_free_models(void) {
    s32 i;

    car_remove_fallen_panels();
    for (i = 0; i < 0xC; i++) {
        if (D_800DAF58[i].unk8 != 0) {
            gfx_free_scene_node(D_800DAF58[i].unk8);
        }
        if (D_800DAF58[i].unk4 != 0) {
            gfx_free_scene_node(D_800DAF58[i].unk4);
        }
    }
    for (i = 0; i < 0xC; i++) {
        if (D_800DB018[i] != 0) {
            sys_free_memory(D_800DB018[i]);
            D_800DB018[i] = 0;
        }
    }
    D_800D6E88 = 0;
    return 1;
}
