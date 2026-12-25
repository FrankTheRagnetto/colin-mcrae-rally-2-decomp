/* car_collect_mud - Makes the player's car get muddy: each wheel that runs faster than 30 mph on certain wet surfaces throws mud on the paintwork. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad[0xA4A]; s16 kind[4]; } Car;
extern s32 D_800D6B2C;
Car *car_get(s32);
s32 car_get_wheel_speed(Car *, u8, s32);
s32 trk_get_wetness_at_car(Car *);
void car_add_mud_from_wheel(s32, s32);
void car_collect_mud(s32 arg0) {
    s32 i;
    s32 t;
    Car *car;
    u8 on;
    if (D_800D6B2C > 0) {
        car_get(arg0);
        for (i = 0; i < 4; i++) {
            car = car_get(arg0);
            on = 0;
            switch (car->kind[i]) {
            case 0:
            case 3:
            case 12:
            case 13:
            case 26:
                if (trk_get_wetness_at_car(car) > 0) {
                    on = 1;
                }
                break;
            }
            if (on) {
                t = car_get_wheel_speed(car_get(arg0), i, 0);
                if (t > 0x1E0000) {
                    car_add_mud_from_wheel(i, t / 60);
                }
            }
        }
    }
}
