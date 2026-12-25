/* gfx_set_car_visibility - Chooses which players' screens show a car, and separately the one or two body parts that stay visible in the view over the bonnet. (a best reading, not sure) */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad0[0xB5]; u8 level; } Obj;
typedef struct { u8 pad0[0x6D8]; Obj *unk6D8; Obj *unk6DC; } Car;
typedef struct { s32 unk0; u8 *type; } Mode;
extern Obj *D_800DA908[];
extern Obj *D_800DA924[];
extern Obj *D_800DA96C[];
extern Car *D_800DE5D0[];
u8 gfx_get_car_view_mask(u8, u8);
Mode *race_get_state_table(void);
u8 race_is_shared_results_stage(void);
void gfx_set_object_visibility(Obj *, u8);

void gfx_set_car_visibility(u8 arg0, u8 arg1, u8 arg2, u8 arg3) {
    u8 a = gfx_get_car_view_mask(arg2, arg1);
    u8 b = gfx_get_car_view_mask(arg3, arg1);

    if (*race_get_state_table()->type != 8 || !race_is_shared_results_stage() || arg1 != 0) {
        gfx_set_object_visibility(D_800DE5D0[arg0]->unk6DC, a);
        gfx_set_object_visibility(D_800DE5D0[arg0]->unk6D8, a);
        if (b != 0) {
            D_800DE5D0[arg0]->unk6DC->level = b;
            if (D_800DA96C[arg0] != 0) {
                D_800DA96C[arg0]->level = b;
            }
            if (D_800DA924[arg0] != 0) {
                D_800DA924[arg0]->level = b;
            }
        }
        if (arg2 != 0 && D_800DA908[arg0] != 0) {
            gfx_set_object_visibility(D_800DA908[arg0], gfx_get_car_view_mask(0, arg1));
        }
    }
}
