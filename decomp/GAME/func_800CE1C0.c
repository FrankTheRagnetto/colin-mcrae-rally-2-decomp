/* trk_reset_route_search - Clears the search that finds which route point is nearest to each of two cars, so that it starts again from the beginning. */
typedef short s16; typedef int s32;
extern s32 D_800E2BE4[2];
extern s16 D_800E2BEC[2];
extern s16 D_800E2BF0[2];
extern s32 D_800E2BF4[2];

void trk_reset_route_search(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        D_800E2BF4[i] = 0;
        D_800E2BE4[i] = 0;
        D_800E2BEC[i] = 0;
        D_800E2BF0[i] = 0;
    }
}
