/* gfx_free_all_scene_nodes - Clean-up job: frees every object of the 3D scene, with the model, light or camera data each one holds. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_80049D5C;
extern M2C_UNK D_80049D60;

s32 gfx_free_all_scene_nodes(void) {
    s32 temp_a0;
    u8 temp_v1;
    void *temp_s1;
    void *var_s0;

    if (D_80049D5C != 0) {
        var_s0 = M2C_FIELD(&D_80049D60, void **, 0);
        if (var_s0 != NULL) {
            do {
                temp_s1 = M2C_FIELD(var_s0, void **, 0);
                if (M2C_FIELD(var_s0, u16 *, 0xBA) & 4) {
                    temp_a0 = M2C_FIELD(var_s0, s32 *, 0x10);
                    if (temp_a0 != 0) {
                        temp_v1 = M2C_FIELD(var_s0, u8 *, 0xB4);
                        switch (temp_v1) {          /* irregular */
                        case 0:
                            gfx_free_model(temp_a0);
                            break;
                        case 2:
                            gfx_free_camera_record(temp_a0);
                            break;
                        case 1:
                            gfx_free_light(temp_a0);
                            break;
                        }
                    }
                    sys_list_remove(&D_80049D60, var_s0);
                    sys_free_memory(var_s0);
                    var_s0 = temp_s1;
                } else {
                    sys_list_remove(&D_80049D60, var_s0);
                    var_s0 = temp_s1;
                }
            } while (var_s0 != NULL);
        }
        M2C_FIELD(&D_80049D60, void **, 0) = NULL;
        M2C_FIELD(&D_80049D60, s32 *, 4) = 0;
        D_80049D5C = 0;
    }
    return 1;
}
