/* car_is_damage_enabled - Tells whether a given car can be dented. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { u8 pad0[0xABA]; s8 unkABA; } Car;
extern u8 D_800DB6E0[];

u8 car_is_damage_enabled(Car *arg0) {
    return D_800DB6E0[arg0->unkABA];
}
