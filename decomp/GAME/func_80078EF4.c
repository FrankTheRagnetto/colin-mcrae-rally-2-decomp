/* cam_finish_cockpit_view - Completes the change to the view from inside the car: shows the interior on the driver's screen and hides the car's outside there, while others still see it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800DA908;
extern M2C_UNK D_800DA924;
extern M2C_UNK D_800DA96C;
extern M2C_UNK D_800DE5D0;

void cam_finish_cockpit_view(void *arg0) {
    s32 temp_s0;
    s32 temp_v0;
    void *temp_s2;

    temp_v0 = M2C_FIELD(arg0, u8 *, 2);
    temp_s2 = *(temp_v0 + &D_800DE5D0);
    if (*(temp_v0 + &D_800DA908) != 0) {
        temp_s0 = gfx_get_car_view_mask(0, M2C_FIELD(arg0, u8 *, 1)) & 0xFF;
        gfx_set_object_visibility(M2C_FIELD(temp_s2, void **, 0x6DC), temp_s0);
        gfx_set_object_visibility(M2C_FIELD(temp_s2, void **, 0x6D8), temp_s0);
        if (*((__typeof__(D_800DA96C) *)((char *)&D_800DA96C + (M2C_FIELD(arg0, u8 *, 2) * 4))) != 0) {
            gfx_set_object_visibility(*((__typeof__(D_800DA96C) *)((char *)&D_800DA96C + (M2C_FIELD(arg0, u8 *, 2) * 4))), gfx_get_own_view_mask(1, M2C_FIELD(arg0, u8 *, 1)) & 0xFF);
        }
        if (*((__typeof__(D_800DA924) *)((char *)&D_800DA924 + (M2C_FIELD(arg0, u8 *, 2) * 4))) != 0) {
            M2C_FIELD(*((__typeof__(D_800DA924) *)((char *)&D_800DA924 + (M2C_FIELD(arg0, u8 *, 2) * 4))), s8 *, 0xB5) = gfx_get_own_view_mask(1, M2C_FIELD(arg0, u8 *, 1));
        }
        gfx_set_object_visibility(*((__typeof__(D_800DA908) *)((char *)&D_800DA908 + (M2C_FIELD(arg0, u8 *, 2) * 4))), gfx_get_own_view_mask(1, M2C_FIELD(arg0, u8 *, 1)) & 0xFF);
        M2C_FIELD(M2C_FIELD(temp_s2, void **, 0x6D8), s8 *, 0xB5) = gfx_get_car_view_mask(1, M2C_FIELD(arg0, u8 *, 1));
        M2C_FIELD(M2C_FIELD(temp_s2, void **, 0x6DC), s8 *, 0xB5) = gfx_get_car_view_mask(1, M2C_FIELD(arg0, u8 *, 1));
    }
}
