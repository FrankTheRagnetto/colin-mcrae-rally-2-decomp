/* car_init_lists_and_pads - At race set-up, lists the cars in number order and gives the first cars to the players' controllers. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32;
extern s16 D_800DE82C[];
extern s8 D_800DE838[];
extern s16 D_800DE858[];
extern s16 D_800DE864;
extern s16 D_800DE868;
u8 race_get_view_count(void);
void car_set_pad_port(s32, s8);

void car_init_lists_and_pads(s32 arg0) {
    s32 i;
    s8 *p;

    for (i = 0; i < arg0; i++) {
        D_800DE82C[i] = i;
        D_800DE858[i] = i;
    }
    D_800DE864 = D_800DE868 = arg0;
    for (i = 5, p = &D_800DE838[i]; i >= 0; i--) {
        *p-- = 0;
    }
    for (i = 0; i < 2; i++) {
        D_800DE838[i] = i;
        if (i >= race_get_view_count()) {
            car_set_pad_port(i, -1);
        }
    }
}
