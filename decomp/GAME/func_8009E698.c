/* car_start_push_chain - After a car has been moved out of a collision, passes the same movement on to the cars touching it, leaving out the car itself and the one it hit. */
typedef unsigned char u8; typedef signed char s8; typedef int s32; typedef unsigned u32;
typedef struct { s32 x, y, z; } V3;
extern u8 D_800DBBB4[];
extern u8 D_800DBBDC[];
extern u8 D_800DBBE4[][6];
extern V3 D_800DBC10;
extern u8 D_800DE398;
void car_push_touching_cars(u8);

void car_start_push_chain(u8 arg0, s8 arg1, V3 *arg2, u8 arg3) {
    s32 i = 5;
    u8 *p = &D_800DBBB4[i];

    D_800DBC10 = *arg2;
    D_800DE398 = arg3;
    do {
        *p-- = 0;
    } while (--i >= 0);
    D_800DBBB4[arg0] = 1;
    if (arg1 != -1)
        D_800DBBB4[arg1] = 1;
    for (i = 0; i < D_800DBBDC[arg0]; i++)
        car_push_touching_cars(D_800DBBE4[arg0][i]);
}
