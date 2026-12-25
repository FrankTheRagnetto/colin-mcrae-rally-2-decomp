/* cam_init_cockpit - Clears everything about the car interiors before they are built, with the wipers still and the driver's hand on the wheel. */
typedef unsigned char u8; typedef short s16; typedef int s32;
extern u8 D_800DA900[];
extern s32 D_800DA908[];
extern s16 D_800DA920[];
extern s32 D_800DA924[];
extern s32 D_800DA95C[];
extern s32 D_800DA964[];
extern s32 D_800DA96C[];
extern u8 D_800DA98C[];
extern s32 D_800DA990[];
extern u8 D_800DA9A0[];
extern s32 D_800DA9A4[];
extern u8 D_800DA9B0[];
extern s32 D_800DA9BC[];
extern s16 D_800DA9D0[];
extern s32 D_800DA9D4[];
void cam_free_cockpit();
void sys_register_cleanup();

void cam_init_cockpit(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        D_800DA9A0[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        D_800DA908[i] = 0;
        D_800DA96C[i] = 0;
        D_800DA924[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        D_800DA95C[i] = 0;
        D_800DA964[i] = 0;
        D_800DA9A4[i] = 0;
        D_800DA9D4[i] = 0;
        D_800DA98C[i] = 1;
        D_800DA9B0[i] = 3;
        D_800DA990[i] = 1;
        D_800DA9D0[i] = 0;
        D_800DA900[i] = 1;
        D_800DA920[i] = 0;
        D_800DA9BC[i] = 0;
    }
    sys_register_cleanup(cam_free_cockpit, 0);
}
