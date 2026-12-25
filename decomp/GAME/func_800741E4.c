/* car_load_aerial_data - Finds, in each car's own data file, the part about its aerials: how many there are, where they stand, their direction and length. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32;
typedef struct { u8 pad[0xABA]; s8 slot; } Car;
extern s32 D_800DA4A4[];
extern s32 D_800DA4C4[];
extern s32 D_800DA4E4[];
extern Car *D_800DE5D0[];
s32 car_get_data_section();

void car_load_aerial_data(s16 *arg0, s16 arg1) {
    s32 i;
    s32 p;
    Car *car;

    i = arg1;
    for (i--; i >= 0; i--) {
        car = D_800DE5D0[arg0[i]];
        p = car_get_data_section(car, 3);
        D_800DA4A4[car->slot] = p;
        p += 0xC;
        D_800DA4C4[car->slot] = p;
        p += 4;
        D_800DA4E4[car->slot] = p;
    }
}
