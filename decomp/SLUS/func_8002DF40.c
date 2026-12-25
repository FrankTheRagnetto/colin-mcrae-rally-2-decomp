/* gfx_register_loaded_node - Adds one object that came ready-made from a model file to the list of all objects in the 3D world, unless it is already in it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80049D60;

s32 gfx_register_loaded_node(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0) == 0) {
        if (!(M2C_FIELD(arg0, u16 *, 0xBA) & 4)) {
            return sys_list_add_first(&D_80049D60, arg0) & 0xFF;
        }
        /* Duplicate return node #4. Try simplifying control flow for better match */
        return 0;
    }
    return 0;
}
