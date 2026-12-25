/* gfx_draw_scene - Draws one complete 3D view from a given camera: updates positions, draws the stage or just the models, then particles, marks and the last touches, inside that view's part of the screen. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 w[3]; } P12;
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { s16 x, y; } XY;
typedef struct { u8 pad[0x30]; P12 area[2]; P12 off[2]; RECT clip[2]; XY ofs[2]; u32 *ot[2]; s32 len; s32 unk84; s16 unk88, unk8A; s32 unk8C, unk90; u16 unk94, unk96; } V;
typedef struct O { u8 pad[0xC]; struct O *next; u8 pad2[0x68]; s32 unk78; u8 pad3[0x3C]; u8 unkB8; u8 b9; u16 unkBA; } O;
typedef struct { u16 a; u16 buf; } G;
extern G *D_80049A00;
extern u8 D_80049C8C;
extern s32 D_80049CF0, D_80049D38, D_80049D3C, D_80049E98;
extern s32 D_8004B2D0[];
extern s32 D_80056EA8[];
void SetColorMatrix(); void SetDrawArea_v3(); void SetDrawOffset_v3(); void gfx_set_screen_clip_size();
void gfx_update_scene_tree(void *, s32, u8); void gfx_update_view_matrix(void *); void gfx_begin_race_view(); void gfx_set_depth_order_range();
void gfx_draw_race_view_extras(); void gfx_draw_model_tree(); void gfx_draw_stage_view(); void gfx_draw_particles(); void gfx_after_view_do_nothing();
void gfx_draw_glows(); void gfx_draw_queued_lines(); void gfx_draw_queued_triangles(); void gfx_draw_sprite_list(); void AddPrim(void *, void *);

s32 gfx_draw_scene(O *arg0, O *arg1, V *arg2, s32 arg3) {
    O *o = arg1;
    V *v = arg2;

    D_80049C8C = 1 << arg3;
    gfx_set_screen_clip_size(arg2->unk88, arg2->unk8A, arg2->unk94, arg2->unk96);
    while (o != 0) {
        o->unkBA |= 0x10;
        o = o->next;
    }
    gfx_update_scene_tree(arg0, arg3, 1);
    gfx_update_view_matrix(arg1);
    gfx_begin_race_view(arg0, arg1, arg2, arg3);
    SetColorMatrix(D_8004B2D0);
    gfx_set_depth_order_range(arg2->ot[D_80049A00->buf], arg2->len);
    if (D_80049E98 == 0) {
        if (arg0 != 0 && (arg0->unkB8 & D_80049C8C)) {
            gfx_update_scene_tree(arg0, arg3, 0);
            gfx_draw_race_view_extras(arg0, arg1, arg2, arg3);
            D_80049CF0 = 0;
            gfx_draw_model_tree(arg0, arg2, D_80056EA8, 0);
        }
    } else {
        gfx_draw_stage_view(arg0, arg1, arg2, arg3);
    }
    gfx_draw_particles(arg1);
    gfx_after_view_do_nothing(arg0, arg1, arg2, arg3);
    gfx_draw_glows(arg1, arg3 & 0xFF);
    gfx_draw_queued_lines(D_80049D38, D_80049D3C);
    gfx_draw_queued_triangles(D_80049D38, D_80049D3C);
    gfx_draw_sprite_list(arg2, arg2->unk8C, arg2->unk90, &arg1->unk78);
    arg2 = v;
    AddPrim(&arg2->ot[D_80049A00->buf][(1 << arg2->len) - 1], &arg2->off[D_80049A00->buf]);
    AddPrim(&arg2->ot[D_80049A00->buf][(1 << arg2->len) - 1], &arg2->area[D_80049A00->buf]);
    SetDrawArea_v3(&arg2->area[D_80049A00->buf], &arg2->clip[D_80049A00->buf]);
    SetDrawOffset_v3(&arg2->off[D_80049A00->buf], &arg2->ofs[D_80049A00->buf]);
    return 1;
}
