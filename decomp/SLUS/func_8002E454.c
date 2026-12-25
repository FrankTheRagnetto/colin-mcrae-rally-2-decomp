/* gfx_create_camera - Creates a camera in the 3D world, attached to a given object, with a starting position and angle. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80049D68;

void *gfx_create_camera(s32 arg0, M2C_UNK arg1, void *arg2, M2C_UNK arg3) {
    s32 temp_v0;
    void *var_s1;

    var_s1 = arg2;
    if (var_s1 == NULL) {
        var_s1 = gfx_create_scene_node(arg3);
    }
    M2C_FIELD(var_s1, u8 *, 0x14) = 0xFF;
    temp_v0 = sys_alloc_memory(8);
    if (temp_v0 == 0) {
        return NULL;
    }
    sys_list_add_first(&D_80049D68, temp_v0);
    gfx_set_node_content(var_s1, 2, temp_v0);
    if (arg2 == NULL) {
        gfx_place_node_from_base(var_s1, arg0, arg1);
    }
    return var_s1;
}
