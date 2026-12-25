/* car_alloc_panels_and_aerials - Reserves the memory for the loose panels and the aerials of all the cars in the race. */
typedef unsigned char u8; typedef int s32;
extern void *D_800D6CAC[];
extern s32 D_800DA408;
extern void **D_800DA474;
void car_free_panels_and_aerials();
void *sys_alloc_memory(s32);
void sys_register_cleanup(void (*)(), s32);

void car_alloc_panels_and_aerials(s32 arg0) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800D6CAC[i] = sys_alloc_memory(arg0 * 0x9C);
    }
    D_800DA474 = sys_alloc_memory(arg0 * 4);
    for (i = 0; i < arg0; i++) {
        D_800DA474[i] = sys_alloc_memory(0x6C);
    }
    D_800DA408 = arg0;
    sys_register_cleanup(car_free_panels_and_aerials, 0);
}
