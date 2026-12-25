/* trk_set_cars_start_route_point - Tells the route tracking where each car begins, giving every car its own starting point along the road. */
typedef int s32; typedef unsigned char u8; typedef short s16;
typedef struct { u8 pad[0x50]; struct { s16 a, b; } e[4]; } S;
extern s32 D_800E2530;
extern S D_800E2580;
void *car_get(s32);
void trk_set_car_route_point(void *, s32);

void trk_set_cars_start_route_point(void) {
    s32 i;

    for (i = 0; i < D_800E2530; i++) {
        trk_set_car_route_point(car_get(i), D_800E2580.e[i].b);
    }
}
