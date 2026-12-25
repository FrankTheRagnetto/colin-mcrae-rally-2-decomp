/* car_remove_fallen_panels - When the race is cleaned up, deletes the body panels that have come off the cars and are lying loose in the world. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad0[0xC]; s32 owner; } Prim;
typedef struct { Prim *prim; u8 pad4[0x98]; } Rec;
extern Rec *D_800D6CAC[];
extern s32 D_800DA408;
s32 gfx_get_scene_root(void);
void gfx_free_scene_node(Prim *);

void car_remove_fallen_panels(void) {
    s32 i, j;

    for (i = 0; i < D_800DA408; i++) {
        for (j = 0; j < 4; j++) {
            Prim *p = D_800D6CAC[j][i].prim;

            if (p != 0 && p->owner == gfx_get_scene_root()) {
                gfx_free_scene_node(D_800D6CAC[j][i].prim);
            }
        }
    }
}
