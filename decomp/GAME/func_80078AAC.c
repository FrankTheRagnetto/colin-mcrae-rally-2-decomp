/* cam_create_cockpit - Builds the interior of the player's car and finds its moving parts: steering wheel, driver's hand, gear lever position and wipers. Only for the first car, and never in arcade races. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 m[3][3]; V3 t; } M;
typedef struct { u8 p0[0x10]; s32 f10, f14; u8 p18[0x30]; M m; u8 p78[0x3C]; s8 fB4; } Obj;
typedef struct { u8 p0[0x6DC]; void *model; u8 p6E0[0x3DB]; u8 fABB; } Car;
extern Obj *D_800DA908[], *D_800DA954[], *D_800DA95C[], *D_800DA964[], *D_800DA9C4[];
extern void *D_800DA924[], *D_800DA96C[], *D_800DA9A4[], *D_800DA9B4[], *D_800DA9D4[];
extern V3 D_800DA93C[];
extern V3 *D_800DA998[];
extern s32 D_800DA984[];
extern u8 D_800DA9A0[];
extern u8 D_800DA9CC[];
extern Car *D_800DE5D0[];
void gfx_set_part_draw_order(void *, s16);
u8 race_is_arcade(void);
void *gfx_create_scene_node(void *);
s32 gfx_move_node_to_parent(void *, void *);
void *gfx_find_node_by_part(void *, s32);
void gfx_set_object_visibility(void *, u8);
void *gfx_prepare_model_file(s32, void *, s32);
void cam_load_cockpit_data(s32);
void cam_create_cockpit_stub(s32);
s16 car_get_count(void);
void cam_create_cockpit(u8 arg0, u8 arg1) {
    Car *c = D_800DE5D0[arg1];
    u8 ok = 1;
    if (arg1 < car_get_count() && c->model != NULL) {
        D_800DA96C[arg1] = gfx_find_node_by_part(c->model, 9);
        D_800DA924[arg1] = gfx_find_node_by_part(c->model, 5);
    } else ok = 0;
    if (arg1 < 2) {
        if (arg1 != 0 || D_800DA95C[0] != NULL || race_is_arcade()) ok = 0;
        if (ok) {
            cam_load_cockpit_data(arg1);
            if (D_800DA984[arg1] != 0) {
                D_800DA908[arg1] = gfx_prepare_model_file(D_800DA984[arg1], c->model, 4);
                gfx_set_object_visibility(D_800DA908[arg1], 0);
                D_800DA95C[arg1] = gfx_create_scene_node(c->model);
                D_800DA9B4[arg1] = gfx_find_node_by_part(D_800DA908[arg1], 0x1A);
                D_800DA964[arg1] = gfx_find_node_by_part(D_800DA908[arg1], 0x1B);
                D_800DA9C4[arg1] = gfx_find_node_by_part(D_800DA908[arg1], 0x1C);
                D_800DA954[arg1] = gfx_create_scene_node(D_800DA908[arg1]);
                D_800DA954[arg1]->m = D_800DA9C4[arg1]->m;
                D_800DA954[arg1]->f10 = 0;
                D_800DA954[arg1]->fB4 = 3;
                D_800DA954[arg1]->f14 = D_800DA9C4[arg1]->f14;
                gfx_move_node_to_parent(D_800DA9C4[arg1], D_800DA908[arg1]);
                D_800DA9CC[arg0] = c->fABB;
                D_800DA95C[arg1]->m.t.x = D_800DA964[arg1]->m.t.x / 12 + D_800DA998[arg1]->x;
                D_800DA95C[arg1]->m.t.y = D_800DA964[arg1]->m.t.y / 12 + D_800DA998[arg1]->y;
                D_800DA95C[arg1]->m.t.z = D_800DA964[arg1]->m.t.z / 12;
                D_800DA93C[arg1].x = D_800DA95C[arg1]->m.t.x;
                D_800DA93C[arg1].y = D_800DA95C[arg1]->m.t.y;
                D_800DA93C[arg1].z = D_800DA95C[arg1]->m.t.z;
                D_800DA9A4[arg1] = gfx_find_node_by_part(D_800DA908[arg1], 0x16);
                D_800DA9D4[arg1] = gfx_find_node_by_part(D_800DA908[arg1], 0x17);
                gfx_set_part_draw_order(D_800DA9A4[arg1], 0x18);
                gfx_set_part_draw_order(D_800DA9D4[arg1], 0x18);
                gfx_set_part_draw_order(gfx_find_node_by_part(D_800DA908[arg1], 0x29), -4);
                gfx_set_part_draw_order(gfx_find_node_by_part(D_800DA908[arg1], 0x15), 0x28);
                cam_create_cockpit_stub(arg1);
                D_800DA9A0[arg1] = 1;
            }
        }
    }
}
