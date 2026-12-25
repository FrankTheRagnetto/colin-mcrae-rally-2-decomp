/* car_alloc_records - Reserves the memory for all the cars of the race and notes where each one is. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad[0xB20]; } Car;
extern Car *D_800D7064;
extern s32 D_800DE5C8;
extern Car *D_800DE5D0[];
void *sys_alloc_memory(s32);
s32 car_free_records(void);
void sys_register_cleanup(s32 (*)(void), s32);

void car_alloc_records(s32 arg0) {
    s32 i;

    D_800D7064 = sys_alloc_memory(arg0 * sizeof(Car));
    D_800DE5C8 = arg0;
    for (i = 0; i < arg0; i++) {
        D_800DE5D0[i] = &D_800D7064[i];
    }
    sys_register_cleanup(car_free_records, 0);
}
