/* car_reset_mud - Forgets all the mud on the car and its list of paintwork areas, ready for a car that is about to be loaded. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { u8 p0[0x14]; s16 x14, x16; u8 x18; u8 p19[3]; } Rec;
extern s32 D_800D6B28;
extern s32 D_800D6B2C;
extern s32 D_800D6B30[];
extern u8 D_800D6B40;
extern u8 D_800D6B41;
extern Rec D_800D8FB8[];
s32 race_get_current_turn(void);
s32 race_get_player_car(s32);
s32 car_get_base_model(s32);

void car_reset_mud(void) {
    s32 i;

    D_800D6B28 = 0;
    for (i = 0; i < D_800D6B2C; i++) {
        D_800D8FB8[i].x14 = 0;
        D_800D8FB8[i].x16 = 0;
        D_800D8FB8[i].x18 = 0;
    }
    for (i = 0; i < 4; i++) {
        D_800D6B30[i] = 0;
    }
    D_800D6B40 = 0;
    D_800D6B2C = 0;
    if (car_get_base_model(race_get_player_car(race_get_current_turn())) == 0) {
        D_800D6B41 = 1;
    } else {
        D_800D6B41 = 0;
    }
}
