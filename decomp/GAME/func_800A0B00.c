/* car_sort_by_physics_detail - At the start of each tick, sorts the cars into those that get the full driving physics and the computer rivals that get a simpler, cheaper version. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { u8 p0[0xABA]; s8 xABA; u8 p1[0xAF2 - 0xABB]; u8 xAF2, xAF3, xAF4, xAF5; u8 p2[0xB19 - 0xAF6]; u8 xB19; u8 p3[4]; u8 xB1E; u8 pB1F; } Car;
extern Car *D_800D7064;
extern s16 D_800DE5CC;
extern s16 D_800DE828;
extern s16 D_800DE82C[];
extern s16 D_800DE840[];
extern s16 D_800DE84C[];
extern s16 D_800DE858[];
extern s16 D_800DE864;
extern s16 D_800DE868;
u8 race_get_view_count(void);
u8 race_has_rival_cars(void);
void car_check_visible(Car *);

void car_sort_by_physics_detail(void) {
    s32 i;

    D_800DE5CC = 0;
    D_800DE828 = 0;
    D_800DE864 = 0;
    for (i = 0; i < D_800DE868; i++) {
        Car *c = &D_800D7064[D_800DE82C[i]];
        c->xAF2 = 0;
        c->xAF5 = 0;
        c->xAF4 = 0;
        c->xAF3 = 0;
        if (c->xB1E == 0) {
            D_800DE84C[D_800DE828] = D_800DE82C[i];
            D_800DE828++;
            D_800DE858[D_800DE864] = D_800DE82C[i];
            D_800DE864++;
        }
    }
    if (race_has_rival_cars()) {
        D_800DE828 = 0;
        D_800DE5CC = 0;
        for (i = 0; i < D_800DE868; i++) {
            if (D_800D7064[i].xB19 != 0 || D_800D7064[D_800DE84C[D_800DE828]].xABA < race_get_view_count()) {
                D_800DE84C[D_800DE828] = D_800DE82C[i];
                D_800D7064[D_800DE84C[D_800DE828]].xAF2 = 0;
                D_800DE828++;
            } else {
                D_800DE840[D_800DE5CC] = D_800DE82C[i];
                D_800D7064[D_800DE840[D_800DE5CC]].xAF2 = 1;
                D_800DE5CC++;
            }
            car_check_visible(&D_800D7064[D_800DE840[D_800DE5CC]]);
        }
    }
}
