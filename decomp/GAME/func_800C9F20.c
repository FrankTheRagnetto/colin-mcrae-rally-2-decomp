/* race_save_start_progress - At the start signal, remembers where on the route every car stands, so that the replay can begin from the same place. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u16 pad[9]; u16 v; s32 pad2[2]; } E;
extern E D_800E2480[];
extern s32 D_800E2530;
extern s16 D_800E25F0[];
extern u16 D_800E2600[];
s32 car_get(s32);
s32 trk_get_car_route_point(s32);
s32 trk_get_previous_route_point(s32);
void race_save_start_progress(void) {
    s32 i;
    for (i = 0; i < D_800E2530; i++) {
        D_800E25F0[i] = trk_get_previous_route_point(trk_get_car_route_point(car_get(i)));
        D_800E2600[i] = D_800E2480[i].v;
    }
}
