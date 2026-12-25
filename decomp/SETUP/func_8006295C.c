/* menu_load_service_car - Loads a player's car for the service area: file, pictures and 3D model, then prepares the shape and adds the dents it already has. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u8 id; s32 f4, f8, fC, f10, f14, f18; } Car;
typedef struct { s32 p[159]; } Big;
extern u8 D_80054B6C[], D_8005B36C[], D_8005B380[], D_8005B394[], D_8005B3A8[], D_8005B3BC[];
extern u8 D_80075D2C;
extern s32 D_80075D30, D_80075D34, D_80079080, D_80079084;
extern Car D_80078F30[];
extern s32 D_80079090[], D_800790C0[], D_800790F0[][4];
extern Big D_8007A150[];
void menu_free_service_cars(void);
void gfx_add_part_draw_order(s32, s32);
s32 loading_get_cars_folder(void);
s32 car_get_file_name(s32);
s32 car_get_base_model(s32);
s32 race_get_game_mode(void);
u8 race_get_player_car(u8);
s32 gfx_find_node_by_part(s32, s32);
void gfx_clear_part_draw_flags(s32, s32);
s32 gfx_prepare_model_file(s32, s32, s32);
s32 gfx_load_picture(s32, s32);
void func_80028448(s32);
void cd_rewind_pack(void);
s32 cd_take_next_pack_item(void);
s32 cd_open_pack(u8 *);
s32 gfx_get_setup_scene(void);
void menu_compute_part_pointers(u8);
void sys_register_cleanup(void (*)(void), s32);
void sprintf(u8 *, u8 *, s32, s32);
void car_prepare_dentable_body(s32);
void gfx_prepare_car_shading(s32);
void car_build_outline_for_setup(Big *, s32);
void car_setup_service_model_parts(s32, u8, s32);
void car_rebuild_damage_for_setup(s32);
s32 menu_load_service_car(s32 arg0) {
    s32 i, v, p, m, t, q;
    u8 id;
    m = gfx_get_setup_scene();
    race_get_game_mode();
    if (D_80075D2C == 0) {
        s32 j;
        sys_register_cleanup(menu_free_service_cars, 0);
        D_80075D2C = 1;
        for (j = 0; j < 12; j++) {
            D_80079090[j] = 0;
            D_800790C0[j] = 0;
        }
    }
    t = race_get_player_car(arg0);
    id = car_get_base_model(t);
    if (t < 5) sprintf(D_80054B6C, D_8005B36C, loading_get_cars_folder(), car_get_file_name(t));
    else if (t < 10) sprintf(D_80054B6C, D_8005B380, loading_get_cars_folder(), car_get_file_name(t));
    else if (t < 15) sprintf(D_80054B6C, D_8005B394, loading_get_cars_folder(), car_get_file_name(t));
    else if (t < 20) sprintf(D_80054B6C, D_8005B3A8, loading_get_cars_folder(), car_get_file_name(t));
    else sprintf(D_80054B6C, D_8005B3BC, loading_get_cars_folder(), car_get_file_name(t));
    D_80079080 = cd_open_pack(D_80054B6C);
    D_80079090[D_80075D30++] = D_80079080;
    for (i = 0; i < 5; i++) cd_take_next_pack_item();
    D_80079084 = cd_take_next_pack_item();
    v = D_80079084;
    cd_take_next_pack_item();
    for (i = 0; i < 4; i++) D_800790F0[arg0][i] = cd_take_next_pack_item();
    D_800790C0[arg0] = v;
    if (arg0 == 0) {
        gfx_load_picture(D_800790C0[0], 0x400);
        func_80028448(0);
        D_80075D34 = -1;
    }
    cd_rewind_pack();
    cd_take_next_pack_item();
    q = cd_take_next_pack_item();
    if (q != 0) {
    p = gfx_prepare_model_file(q, m, 4);
    { s32 z = gfx_find_node_by_part(p, 5); D_80078F30[arg0].f8 = p; D_80078F30[arg0].f4 = z; }
    D_80078F30[arg0].id = id;
    D_80078F30[arg0].fC = gfx_find_node_by_part(p, 1);
    D_80078F30[arg0].f10 = gfx_find_node_by_part(p, 2);
    D_80078F30[arg0].f14 = gfx_find_node_by_part(p, 3);
    D_80078F30[arg0].f18 = gfx_find_node_by_part(p, 4);
    gfx_add_part_draw_order(gfx_find_node_by_part(p, 6), 3);
    gfx_clear_part_draw_flags(gfx_find_node_by_part(p, 9), 1);
    gfx_clear_part_draw_flags(gfx_find_node_by_part(p, 11), 1);
    gfx_clear_part_draw_flags(gfx_find_node_by_part(p, 12), 1);
    car_prepare_dentable_body(arg0);
    gfx_prepare_car_shading(p);
    car_build_outline_for_setup(&D_8007A150[arg0], arg0);
    car_setup_service_model_parts(arg0, id, p);
    car_rebuild_damage_for_setup(arg0);
    menu_compute_part_pointers(id);
        return 1;
    }
    return 0;
}
