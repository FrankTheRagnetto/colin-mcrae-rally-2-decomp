/* car_set_damage_enabled - Chooses whether a given car can be dented and damaged. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_800DB6E0[];
void car_set_damage_enabled(s32 arg0, s32 arg1) { D_800DB6E0[arg1] = arg0; }
