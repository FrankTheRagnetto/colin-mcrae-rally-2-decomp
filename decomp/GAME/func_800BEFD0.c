/* trk_free_knockable_models - Gives back the memory of the models and lists used for knocked-down roadside objects when the race is closed. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 x0, x4; } Obj;
extern Obj *D_800D732C;
extern Obj **D_800D7330;
extern Obj *D_800D7334;
extern u8 D_800E19D8;
s32 sys_free_memory(void *);

void trk_free_knockable_models(void) {
    s32 i;

    if (D_800D732C != 0) sys_free_memory(D_800D732C);
    if (D_800D7334 != 0) sys_free_memory(D_800D7334);
    if (D_800D7330 != 0) {
        for (i = 0; i < D_800E19D8; i++) {
            if (D_800D7330[i] != 0 && D_800D7330[i]->x4 != 0) sys_free_memory(D_800D7330[i]);
        }
        sys_free_memory(D_800D7330);
    }
    D_800E19D8 = 0;
}
