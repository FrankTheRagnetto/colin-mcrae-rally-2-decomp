/* trk_reset_all_route_progress - Sends every car's place on the route back to its starting point for a new run. */
typedef short s16; typedef int s32;
typedef struct { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s16 unk14; s16 unk16; } Entry;
extern Entry D_800E2C00[];
void trk_reset_route_search();

void trk_reset_all_route_progress(void) {
    s32 i;

    for (i = 0; i < 6; i++) {
        D_800E2C00[i].unk0 = D_800E2C00[i].unk4;
        D_800E2C00[i].unk8 = 0;
        D_800E2C00[i].unk14 = 0;
        D_800E2C00[i].unkC = 0;
    }
    trk_reset_route_search();
}
