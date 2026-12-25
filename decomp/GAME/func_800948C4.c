/* car_free_damage_memory - Gives back all the memory used for car damage when the race is closed: damage records, stored knocks and the copies of the undamaged bodies. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad[0x45C]; s32 n; u8 pad2[0x24]; } T;
extern T *D_800D6F60;
extern void *D_800D6F64;
extern s32 **D_800D6F68;
extern s32 *D_800D6F6C;
extern s32 D_800DB6DC;
void sys_free_memory();

s32 car_free_damage_memory(void) {
    s32 i, j;

    if (D_800D6F68 != 0) {
        for (i = 0; i < D_800DB6DC; i++) {
            if (D_800D6F68[i] != 0) {
                for (j = 0; j < D_800D6F60[i].n; j++) {
                    if (D_800D6F68[i][j] != 0) {
                        sys_free_memory(D_800D6F68[i][j]);
                    }
                }
                sys_free_memory(D_800D6F68[i]);
            }
        }
        sys_free_memory(D_800D6F68);
    }
    if (D_800D6F6C != 0) {
        for (i = 0; i < D_800DB6DC; i++) {
            if (D_800D6F6C[i] != 0) {
                sys_free_memory(D_800D6F6C[i]);
            }
        }
        sys_free_memory(D_800D6F6C);
    }
    if (D_800D6F60 != 0) {
        sys_free_memory(D_800D6F60);
    }
    if (D_800D6F64 != 0) {
        sys_free_memory(D_800D6F64);
    }
    D_800DB6DC = 0;
    return 1;
}
