/* car_has_adjustable_drive_split - Tells whether the player can change how a car model shares its power between front and rear wheels. */
typedef unsigned char u8; typedef int s32;
extern u8 D_80049220[];
u8 car_has_adjustable_drive_split(s32 arg0) {
    return D_80049220[arg0];
}
