/* car_alloc_damage_memory - Reserves the memory for the damage of every car in the race, and arranges for it to be given back at the end. */
typedef int s32; typedef unsigned char u8;
typedef struct { u8 b[0x484]; } Car;
extern Car *D_800D6F60;
extern void *D_800D6F64;
extern s32 *D_800D6F68;
extern s32 *D_800D6F6C;
extern Car *D_800DB634[];
extern s32 D_800DB6DC;
void *sys_alloc_memory(s32);
void car_free_damage_memory();

void car_alloc_damage_memory(s32 arg0) {
    s32 i;

    D_800D6F60 = sys_alloc_memory(arg0 * 0x484);
    D_800D6F64 = sys_alloc_memory(arg0 * 0x25F);
    D_800D6F68 = sys_alloc_memory(arg0 * 4);
    D_800D6F6C = sys_alloc_memory(arg0 * 4);
    D_800DB6DC = arg0;
    for (i = 0; i < D_800DB6DC; i++) {
        D_800D6F68[i] = 0;
        D_800DB634[i] = &D_800D6F60[i];
    }
    sys_register_cleanup(car_free_damage_memory, 0);
}
