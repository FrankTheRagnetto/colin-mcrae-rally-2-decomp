/* gfx_update_view_light_blend - Works out, for one player's view, how far the look of the stage has moved from its starting light and weather to its final one, following the car along the route. (a best reading, not sure) */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 unk0, unk4; s32 unk8, unkC, unk10; } A;
typedef struct { u8 pad[0x28]; s32 unk28, unk2C, unk30; u32 unk34, unk38; } G;
extern void *D_800DE5D0[];
extern G D_800E3CD0;
u8 track_is_night(void);
u8 cam_get_watched_car(u8);
u32 trk_get_car_route_point(void *);
u8 trk_is_loop_stage(void);
s32 trk_get_car_route_section_fraction(void *);
s32 math_mul_fixed(s32, s32);

void gfx_update_view_light_blend(A *arg0, s32 arg1) {
    void *o;

    if (!trk_is_loop_stage()) {
        if (!track_is_night()) {
            o = D_800DE5D0[cam_get_watched_car(arg1)];
            arg0->unk0 = trk_get_car_route_point(o);
        } else {
            o = D_800DE5D0[arg1];
            arg0->unk0 = trk_get_car_route_point(o);
        }
        if (arg0->unk0 != arg0->unk4) {
            arg0->unk4 = arg0->unk0;
            if (arg0->unk0 <= D_800E3CD0.unk34) {
                arg0->unk8 = D_800E3CD0.unk28;
            } else if (arg0->unk0 >= D_800E3CD0.unk38) {
                arg0->unk8 = D_800E3CD0.unk2C;
            } else {
                arg0->unk8 = (arg0->unk0 - D_800E3CD0.unk34) << 16;
                arg0->unk8 = math_mul_fixed(arg0->unk8, D_800E3CD0.unk30);
                arg0->unk8 += D_800E3CD0.unk28;
            }
        }
        if (arg0->unk0 < D_800E3CD0.unk38 && arg0->unk0 >= D_800E3CD0.unk34) {
            arg0->unkC = math_mul_fixed(D_800E3CD0.unk30, trk_get_car_route_section_fraction(o));
        } else {
            arg0->unkC = 0;
        }
        arg0->unk10 = arg0->unk8 + arg0->unkC;
    }
}
