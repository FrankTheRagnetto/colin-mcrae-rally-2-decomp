/* menu_map_select_stage - Moves the stage map to another stage and hands over the zoom in progress, so the picture does not jump back. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8007C818;
s32 sys_get_clock_hundredths(void);
extern s8 D_8007C91C;
extern s32 D_8007C920;
extern M2C_UNK D_8007C95C;

void menu_map_select_stage(s32 arg0, s32 arg1) {
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_a1_4;
    s32 temp_a1_5;
    s32 temp_a1_6;
    s32 temp_a1_7;
    s32 temp_a1_8;
    s32 temp_a1_9;
    s32 temp_s1;
    s32 var_a0;
    s32 var_a1;
    u8 temp_a1;
    void *temp_v0;
    void *temp_v1;

    var_a0 = arg0;
    var_a1 = arg1;
    temp_s1 = var_a0;
    if (D_8007C91C != temp_s1) {
        if ((D_8007C91C != -1) && (temp_s1 != -1)) {
            temp_v1 = (__typeof__(D_8007C95C) *)((char *)&D_8007C95C + (D_8007C91C * 0x50));
            temp_v0 = (__typeof__(D_8007C95C) *)((char *)&D_8007C95C + (temp_s1 * 0x50));
            temp_a1 = M2C_FIELD(temp_v1, u8 *, 0x4D);
            M2C_FIELD(temp_v1, u8 *, 0x4D) = (u8) M2C_FIELD(temp_v0, u8 *, 0x4D);
            M2C_FIELD(temp_v0, u8 *, 0x4D) = temp_a1;
            temp_a1_2 = M2C_FIELD(temp_v1, s32 *, 0x20);
            M2C_FIELD(temp_v1, s32 *, 0x20) = (s32) M2C_FIELD(temp_v0, s32 *, 0x20);
            M2C_FIELD(temp_v0, s32 *, 0x20) = temp_a1_2;
            temp_a1_3 = M2C_FIELD(temp_v1, s32 *, 0x1C);
            M2C_FIELD(temp_v1, s32 *, 0x1C) = (s32) M2C_FIELD(temp_v0, s32 *, 0x1C);
            M2C_FIELD(temp_v0, s32 *, 0x1C) = temp_a1_3;
            temp_a1_4 = M2C_FIELD(temp_v1, s32 *, 0x2C);
            M2C_FIELD(temp_v1, s32 *, 0x2C) = (s32) M2C_FIELD(temp_v0, s32 *, 0x2C);
            M2C_FIELD(temp_v0, s32 *, 0x2C) = temp_a1_4;
            temp_a1_5 = M2C_FIELD(temp_v1, s32 *, 0x18);
            M2C_FIELD(temp_v1, s32 *, 0x18) = (s32) M2C_FIELD(temp_v0, s32 *, 0x18);
            M2C_FIELD(temp_v0, s32 *, 0x18) = temp_a1_5;
            temp_a1_6 = M2C_FIELD(temp_v1, s32 *, 0x24);
            M2C_FIELD(temp_v1, s32 *, 0x24) = (s32) M2C_FIELD(temp_v0, s32 *, 0x24);
            M2C_FIELD(temp_v0, s32 *, 0x24) = temp_a1_6;
            temp_a1_7 = M2C_FIELD(temp_v1, s32 *, 0x28);
            M2C_FIELD(temp_v1, s32 *, 0x28) = (s32) M2C_FIELD(temp_v0, s32 *, 0x28);
            M2C_FIELD(temp_v0, s32 *, 0x28) = temp_a1_7;
            temp_a1_8 = M2C_FIELD(temp_v1, s32 *, 0x48);
            M2C_FIELD(temp_v1, s32 *, 0x48) = (s32) M2C_FIELD(temp_v0, s32 *, 0x48);
            M2C_FIELD(temp_v0, s32 *, 0x48) = temp_a1_8;
            temp_a1_9 = M2C_FIELD(temp_v1, s32 *, 0x44);
            M2C_FIELD(temp_v1, s32 *, 0x44) = (s32) M2C_FIELD(temp_v0, s32 *, 0x44);
            var_a0 = M2C_FIELD(temp_v0, s32 *, 0x40);
            M2C_FIELD(temp_v0, s32 *, 0x44) = temp_a1_9;
            var_a1 = M2C_FIELD(temp_v1, s32 *, 0x40);
            M2C_FIELD(temp_v1, s32 *, 0x40) = var_a0;
            M2C_FIELD(temp_v0, s32 *, 0x40) = var_a1;
        }
        { s32 *p = &D_8007C818; *p = sys_get_clock_hundredths(); }
        D_8007C920 = 0;
        D_8007C91C = (s8) temp_s1;
    }
}
