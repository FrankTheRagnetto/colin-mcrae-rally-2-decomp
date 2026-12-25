/* car_free_lamp_records - Gives back the memory of every car's lamp record when the race is unloaded. */
typedef int s32;
extern s32 D_800D6B10;
extern s32 D_800D8F2C[];
void sys_free_memory();

s32 car_free_lamp_records(void) {
    s32 i;

    for (i = 0; i < D_800D6B10; i++) {
        sys_free_memory(D_800D8F2C[i]);
    }
    D_800D6B10 = 0;
    return 1;
}
