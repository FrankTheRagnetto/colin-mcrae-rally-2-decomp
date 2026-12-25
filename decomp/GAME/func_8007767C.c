/* cam_load_on_car_spots - Finds, in each car's own data file, the list of places where the on-car cameras are fixed. */
typedef short s16; typedef int s32;
extern s32 D_800DA6A0[];
extern s32 D_800DE5D0[];
s16 car_get_count(void);
s32 car_get_data_section(s32, s32);

void cam_load_on_car_spots(void) {
    s32 i;

    for (i = 0; i < car_get_count(); i++) {
        D_800DA6A0[i] = car_get_data_section(D_800DE5D0[i], 4);
    }
}
