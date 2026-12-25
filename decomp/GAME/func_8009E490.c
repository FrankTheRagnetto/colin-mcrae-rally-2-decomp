/* car_run_collisions - Handles all the collisions of one race tick: cars against each other, then each car against the scenery and the walls beside the road. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32;
typedef struct { s32 m[12]; } Mtx;
typedef struct { u8 pad0[0x28]; u8 unk28, unk29; Mtx unk2C; Mtx unk5C; u8 pad8C[8]; } Hit;
typedef struct { u8 pad0[0xABA]; s8 unkABA; u8 padABB[0x37]; u8 unkAF2; u8 padAF3[0x2D]; } Car;
extern Hit D_800DB838[];
void car_check_walls(Car *, s32);
void car_collide_with_scenery(Car *);
s32 race_cars_can_collide(void);
s32 ai_get_road_edge_distance(s32);
void car_check_car_collisions(Car *, s16 *, s16);

void car_run_collisions(Car *arg0, s16 *arg1, s16 arg2) {
    s32 i;
    s32 n;

    i = arg2;
    while (--i >= 0) {
        n = arg1[i];
        D_800DB838[n].unk28 = 0;
    }
    if ((u8)race_cars_can_collide()) {
        car_check_car_collisions(arg0, arg1, arg2);
    }
    i = arg2;
    while (--i >= 0) {
        Car *c;
        Hit *h;

        n = arg1[i];
        c = &arg0[n];
        h = &D_800DB838[n];
        if (c->unkAF2 == 0) {
            car_collide_with_scenery(c);
        }
        if (c->unkAF2 == 0 || ai_get_road_edge_distance(c->unkABA) <= 0x1FFFF) {
            car_check_walls(c, n);
        }
        h->unk29 = h->unk28;
        if (h->unk29) {
            h->unk5C = h->unk2C;
        }
    }
}
