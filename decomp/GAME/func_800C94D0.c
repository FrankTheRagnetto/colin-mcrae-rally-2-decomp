/* race_update_checkpoints - Each tick checks how far every car has moved along the route and notices when it passes a checkpoint, completes a lap or finishes. */
typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef int s32;
typedef struct { u8 pad[0x16]; u8 unk16, unk17, unk18, unk19, unk1A, unk1B; } Entry;
extern Entry D_800E2480[];
s32 car_get(s32);
s16 car_get_count(void);
u16 trk_get_car_reached_route_point();
s32 trk_get_previous_route_point();
void race_advance_car_progress();

void race_update_checkpoints(void) {
    s32 n;
    s32 i;

    n = car_get_count();
    for (i = 0; i < n; i++) {
        D_800E2480[i].unk16 = 0;
        D_800E2480[i].unk17 = 0;
        D_800E2480[i].unk18 = 0;
        D_800E2480[i].unk19 = 0;
        if (D_800E2480[i].unk1A == 0) {
            race_advance_car_progress(i, trk_get_previous_route_point(trk_get_car_reached_route_point(car_get(i))));
        }
    }
}
