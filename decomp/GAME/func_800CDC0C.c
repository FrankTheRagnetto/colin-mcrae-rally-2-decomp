/* trk_get_car_stage_fraction - Tells how much of the stage a car has covered, from 0 at the start to 1 at the finish, counting all the laps on loop stages. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x0, x4, dist, xC, x10, x14; } Rec;
typedef struct { u8 pad[0xABA]; s8 id; } Car;
extern u8 D_800E2BA8;
extern s32 D_800E2BAC;
extern s16 D_800E2BFE;
extern Rec D_800E2C00[];
u8 race_get_lap_count(void);

s32 trk_get_car_stage_fraction(Car *c) {
    s32 r = 0;
    u8 done; s32 t;

    if (D_800E2BAC != 0) {
        if (c) done = 0;
        done = 0;
        if (D_800E2BA8 != 0) {
            if (D_800E2C00[c->id].dist >= D_800E2BAC * race_get_lap_count()) {
                r = 0x10000;
                done = 1;
            }
        } else {
            if (D_800E2C00[c->id].dist >= D_800E2BAC) {
                r = 0x10000;
                done = 1;
            }
        }
        if (!done) {
            r = (D_800E2C00[c->id].dist << 16) / D_800E2BFE;
            if (r < 0) {
                r = 0;
            } else if (r > 0x10000) {
                r = 0x10000;
            }
        }
    }
    return r;
}
