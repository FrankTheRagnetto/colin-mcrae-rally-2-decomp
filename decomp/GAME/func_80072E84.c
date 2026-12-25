/* car_check_panels_come_loose - Checks the damage on four areas of the bodywork and makes the matching panel come loose when it is too high. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 unk0; u8 pad[0x98]; } Rec;
typedef struct { u8 pad[0xABA]; s8 unkABA; } Car;
typedef struct { u8 pad[0x240]; s32 unk240[4]; } Prof;
extern Rec *D_800D6CAC[];
extern u8 D_800DA500[];
extern s32 D_800DA514[];
extern Car *D_800DA540;
extern Prof *D_800DA544;
void *car_get_model_info(s32);

void car_check_panels_come_loose(void) {
    s32 i;

    if (M2C_FIELD(car_get_model_info(D_800DA540->unkABA), u8 *, 0xC) == 0x43) {
        for (i = 3; i >= 0; i--) {
            if (!(car_is_body_part_lost(D_800DA540, i) & 0xFF) && D_800D6CAC[i][D_800DA540->unkABA].unk0 == 0
                && D_800DA544->unk240[D_800DA500[i]] > D_800DA514[i]) {
                car_start_loose_panel(i);
            }
        }
    }
}
