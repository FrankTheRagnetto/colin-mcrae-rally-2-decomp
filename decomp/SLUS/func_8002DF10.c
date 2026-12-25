/* gfx_mark_node_changed - Notes that an object of the 3D scene and all it is attached to have changed, so their positions are worked out again before drawing. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
void gfx_mark_node_changed(void *arg0) {
    void *var_a0;

    var_a0 = arg0;
    if (var_a0 != NULL) {
        do {
            M2C_FIELD(var_a0, u16 *, 0xBA) = (u16) (M2C_FIELD(var_a0, u16 *, 0xBA) | 1);
            var_a0 = M2C_FIELD(var_a0, void **, 0xC);
        } while (var_a0 != NULL);
    }
}
