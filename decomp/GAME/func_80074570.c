/* car_free_panels_and_aerials - Gives back the memory of the loose panels and aerials when the race ends. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern void *D_800D6CAC[];
extern s32 D_800DA408;
extern void **D_800DA474;
void sys_free_memory(void *);
s32 car_free_panels_and_aerials(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (D_800D6CAC[i] != 0) {
            sys_free_memory(D_800D6CAC[i]);
        }
    }
    if (D_800DA474 != 0) {
        for (i = 0; i < D_800DA408; i++) {
            if (D_800DA474[i] != 0) {
                sys_free_memory(D_800DA474[i]);
            }
        }
        sys_free_memory(D_800DA474);
    }
    D_800DA408 = 0;
    return 1;
}
