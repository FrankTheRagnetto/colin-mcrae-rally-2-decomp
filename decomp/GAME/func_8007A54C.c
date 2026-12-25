/* cam_free_cockpit - Removes the car interiors and gives back their memory when the race ends. */
typedef unsigned char u8; typedef int s32;
extern s32 D_800DA908[], D_800DA954[], D_800DA95C[], D_800DA964[], D_800DA984[], D_800DA9A4[], D_800DA9D4[];
s32 sys_free_memory(u8 *);
s32 gfx_free_scene_node(void *);

s32 cam_free_cockpit(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (D_800DA908[i] != 0) {
            if (D_800DA954[i] != 0) {
                gfx_free_scene_node((void *)D_800DA954[i]);
            }
            gfx_free_scene_node((void *)D_800DA908[i]);
            D_800DA954[i] = 0;
            D_800DA95C[i] = 0;
            D_800DA964[i] = 0;
            D_800DA9A4[i] = 0;
            D_800DA9D4[i] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        if (D_800DA984[i] != 0) {
            sys_free_memory((u8 *)D_800DA984[i]);
        }
    }
    return 1;
}
