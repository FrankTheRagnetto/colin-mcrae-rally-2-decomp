/* car_register_loose_panel - Remembers which piece of a car's 3D model is each of the four panels that can come loose. */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad0[0xABA]; s8 slot; } Car;
extern s32 D_800DA414[][6];
extern u8 D_800DA504[];

void car_register_loose_panel(Car *arg0, s32 arg1, s32 arg2) {
    s32 i;

    for (i = 3; i >= 0; i--) {
        if (arg2 == D_800DA504[i]) {
            D_800DA414[i][arg0->slot] = arg1;
        }
    }
}
