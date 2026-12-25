/* car_free_model_parts - Gives back the memory that held each car's list of model pieces and textures when the race is over. */
typedef int s32;
extern s32 D_800D6B1C;
extern s32 D_800D8F50[];
extern s32 D_800D8F70[];
void sys_free_memory(s32);

s32 car_free_model_parts(void) {
    s32 i;

    for (i = 0; i < D_800D6B1C; i++) {
        sys_free_memory(D_800D8F50[i]);
        sys_free_memory(D_800D8F70[i]);
    }
    D_800D6B1C = 0;
    return 1;
}
