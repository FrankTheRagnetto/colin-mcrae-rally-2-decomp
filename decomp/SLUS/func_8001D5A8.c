/* save_is_car_available - Tells whether a player may use a car: because they have won it, or, if secret names are allowed to count, because one of those opens it. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 a : 18; u32 team : 4; u32 b : 10; u8 pad[0x2C]; } Player;
typedef struct { u8 pad[0x4C]; u32 cars : 21; u32 rest : 11; u8 pad50[0x5FC]; } Team;
extern Player D_8004E050[];
extern Team D_8004E354[];
u8 save_is_secret_name_active(s32);

s32 save_is_car_available(s32 p, s32 car, u8 cheat) {
    if (D_8004E050[p].team == 15) return 0;
    if (cheat) {
        if (save_is_secret_name_active(12)) return 1;
        if (car == 7 && save_is_secret_name_active(0)) return 1;
        if (car == 16 && save_is_secret_name_active(1)) return 1;
        if (car == 15 && save_is_secret_name_active(2)) return 1;
        if (car == 20 && save_is_secret_name_active(3)) return 1;
    }
    { s32 m = 1 << car; return (m & D_8004E354[D_8004E050[p].team].cars) != 0; }
}
