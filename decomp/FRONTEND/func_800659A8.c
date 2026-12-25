/* race_pick_rival_car - Picks at random one of the twelve ordinary cars for the arcade rivals, never the same model as the two cars it is told to avoid. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern u8 D_8009A7E0[];
extern s32 D_8009A7E8;
s32 car_get_base_model(s32);
s32 rand(void);

s32 race_pick_rival_car(s32 arg0, s32 arg1) {
    s32 i;
    s32 n;

    for (i = 0; i < 6; i++) D_8009A7E0[i] = 0;
    D_8009A7E0[car_get_base_model(arg0)] = 1;
    D_8009A7E0[car_get_base_model(arg1)] = 1;
    n = 12;
    D_8009A7E8 = rand() % n;
    while (D_8009A7E0[car_get_base_model(D_8009A7E8)] == 1) {
        D_8009A7E8 = rand() % 12;
    }
    return D_8009A7E8;
}
