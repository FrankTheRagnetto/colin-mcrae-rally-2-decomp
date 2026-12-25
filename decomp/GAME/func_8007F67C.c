/* car_load_model - Loads one car from disc: decides which car it is, picks a model with more or less detail for the game mode and split screen, loads model and paint, and puts it on the start line. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u32 w; u8 pad4[4]; void *p8; } Obj;
typedef struct { u32 lo : 3; u32 type : 3; u32 mid : 6; u32 n : 4; u32 hi : 16; } Head;
typedef struct { u32 a : 5; u32 b : 5; u32 c : 22; } Pair;
typedef struct { s8 car; u8 pad1[3]; void *b; void *a; s8 kind; u8 padD[3]; } Slot;
typedef struct { u8 pad0[0x6D8]; void *m; u8 pad6DC[0x1C]; void *w[5]; u8 pad70C[0x3BD]; u8 kAC9; } Car;
typedef struct { s32 a[2]; s32 b[2]; } P16;
s32 car_get_base_model(s32);
u8 race_get_player_count(void);
u8 race_get_game_mode(void);
u8 race_is_taking_turns(void);
u8 race_is_ghost_enabled(void);
void race_set_player_car(u8, u8);
u8 race_get_player_car(u8);
u8 track_get_stage(void);
u8 race_get_rival_count(void);
Head *race_get_knockout_bracket(void);
u8 race_get_view_count(void);
u8 race_is_super_special_stage(void);
u8 race_has_rival_cars(void);
u8 race_is_head_to_head_stage(void);
u8 race_is_time_trial(void);
u8 car_get_rival_car(u32);
s32 car_get_arcade_slot_car(s32);
u8 race_is_championship_finale(void);
s32 race_get_championship_place(s32);
void sprintf(void *, void *, ...);
void sys_resize_memory(s32, s32);
void gfx_move_node_to_parent(void *, void *);
void *gfx_find_node_by_part(void *, s32);
void gfx_move_model_textures(void *, s16, s16, s32);
void *gfx_prepare_model_file(void *, s32, s32);
void gfx_set_colour_strength(s32);
s32 gfx_get_colour_strength(void);
void gfx_mark_ghost_model(void *);
s32 rand(void);
void gfx_load_picture(s32, s32);
void gfx_shift_next_picture(s32, s32, s32);
void *cd_take_next_pack_item(void);
s32 cd_open_pack(void *);
void car_reset_mud(void);
void car_add_mud_area(void *, void *);
s32 gfx_get_scene_root(void);
u8 race_get_current_turn(void);
s32 race_get_player_setup(void);
void cam_set_cockpit_file(s32, void *);
void *car_build_file_path(s32);
u8 race_get_car_count(void);
void gfx_load_car_textures(s32, s32, s32);
void car_place_at_start(void *, void *, s32, u8, s32, void *, s32);
void car_prepare_part_shading(void *);
void car_set_damage_enabled(s32, s32);
void car_prepare_model_shading(void *);
s32 ai_get_ghost_player(void);
Car *car_get(s32);
void car_clear_tyre_dirt(s32, s32);
void race_get_start_position(s32, s32, void *);
s32 race_get_player_competitor_number(s32);
void gfx_set_car_part_views(s32);
s32 car_get_random_pick_model(s32);
s32 ai_get_head_to_head_rival(s32);
extern u8 D_80054B6C[];
extern u8 D_8005B428[];
extern u8 D_8005B430[];
extern u8 D_8005B438[];
extern s32 D_800D6E88;
extern u8 D_800D6E8C;
extern s32 D_800D6E90;
extern s32 D_800D6E94;
extern s32 D_800D6E98[];
extern s32 D_800D6EB8;
extern void *D_800DAF18[];
extern s32 D_800DAF38[];
extern s32 D_800DAF44;
extern s32 D_800DAF48;
extern Slot D_800DAF58[];
extern s32 D_800DB018[];
extern s32 D_800DB048;
extern s32 D_800DB04C;
extern s32 D_800DB050[];

s32 car_load_model(s32 arg0)
{
    u8 last;
    u8 human;
    u8 split;
    u8 demo;
    u8 two;
    u8 kind2;
    s32 mode;
    s32 id;
    Pair *p;
    s32 type;
    u8 rnd;
    s32 car;
    s32 n;
    s32 carId;
    s32 kind;
    s32 best;
    s32 i;
    s32 j;
    s32 k;
    s32 h;
    void *a;
    void *b;
    void *t;
    void *rows;
    s32 off;
    s32 *w;
    u8 *row;
    void *mem;
    s32 paint;
    s32 z;
    Car *c;
    u8 flag;

    id = 0;
    p = 0;
    last = 0;
    type = race_get_game_mode();
    human = arg0 < race_get_view_count();
    split = 0;
    if (race_get_view_count() >= 2) {
        split = race_is_taking_turns() == 0;
    }
    demo = type == 5 || type == 6;
    rnd = type == 4;
    two = 0;
    kind2 = 0;
    switch (race_get_player_setup()) {
    case 4:
        id = arg0 + race_get_current_turn();
        break;
    case 0:
    case 1:
        id = arg0;
        break;
    case 2:
    case 3: {
        Head *q = race_get_knockout_bracket();
        switch (q->type) {
        case 1:
            p = (Pair *)((u8 *)q + (q->n * 12 + 0x58));
            break;
        case 2:
            p = (Pair *)((u8 *)q + (q->n * 12 + 0x28));
            break;
        case 3:
            p = (Pair *)((u8 *)q + (q->n * 12 + 0x10));
            break;
        case 4:
            p = (Pair *)(q + 1);
            break;
        }
        if (arg0 == 0) {
            id = p->a;
        } else {
            id = p->b;
        }
        break;
    }
    }
    if (!rnd) {
        if ((type == 3 || type == 7) && race_is_ghost_enabled()) {
            if (race_has_rival_cars()) {
                n = race_get_rival_count() + race_get_view_count();
            } else {
                n = race_get_car_count();
            }
            if (race_is_time_trial() && race_is_ghost_enabled()) {
                n++;
            }
            if (arg0 == n - 1) {
                last = 1;
            }
        }
        if (last) {
            car = ai_get_ghost_player();
            if (car == -1) {
                car = 0;
            }
            carId = race_get_player_car(car);
        } else if (race_is_head_to_head_stage()) {
            if (arg0 < race_get_view_count()) {
                carId = race_get_player_car(id);
            } else {
                carId = car_get_rival_car(ai_get_head_to_head_rival(race_get_current_turn()));
            }
        } else if (race_is_championship_finale()) {
            s32 m = 0;
            best = 0x63;
            for (i = 0; i < race_get_player_count(); i++) {
                if (race_get_championship_place(race_get_player_competitor_number(i)) < best) {
                    best = race_get_championship_place(race_get_player_competitor_number(i));
                    m = i;
                }
            }
            carId = race_get_player_car(m);
        } else {
            carId = race_get_player_car(id);
        }
        car = car_get_base_model(carId);
    } else {
        if (arg0 == 0) {
            do {
                car = rand() % 6;
            } while (car == D_800D6EB8);
            D_800D6EB8 = car;
        } else {
            car = D_800D6EB8;
        }
        carId = car_get_random_pick_model(car);
        race_set_player_car(arg0, carId);
    }
    switch (type) {
    case 5:
    case 6:
        if (human) {
            kind = 0x44;
            if (split) {
                kind = 0x45;
            }
        } else {
            kind = 0x45;
            if (split) {
                kind = 0x46;
            }
            kind2 = 0x46;
            carId = car_get_arcade_slot_car(arg0);
            car = car_get_base_model(carId);
            two = 1;
        }
        mode = 3;
        break;
    case 3:
    case 7:
        if (race_is_ghost_enabled()) {
            if (race_has_rival_cars()) {
                n = race_get_rival_count() + race_get_view_count();
            } else {
                n = race_get_car_count();
            }
            if (race_is_time_trial() && race_is_ghost_enabled()) {
                n++;
            }
            kind = 0x44;
            if (arg0 == n - 1) {
                kind = 0x45;
            } else if (split) {
                kind = 0x45;
            }
        } else {
            kind = 0x43;
            if (split) {
                kind = 0x45;
            }
        }
        mode = 1;
        if (kind >= 0x45) {
            mode = 3;
        }
        break;
    default:
        if (race_is_super_special_stage() || split) {
            kind = 0x44;
        } else {
            kind = 0x43;
        }
        mode = 1;
        break;
    case 4:
        kind = 0x44;
        mode = 1;
        break;
    }
    paint = car;
    D_800DB050[arg0] = carId;
    sprintf(D_80054B6C, D_8005B428, car_build_file_path(carId), kind, mode);
    sprintf(D_80054B6C, D_8005B430, D_80054B6C, D_8005B438);
    D_800DB048 = cd_open_pack(D_80054B6C);
    if (D_800DB048 != 0) {
    D_800DB018[D_800D6E88++] = D_800DB048;
    gfx_load_car_textures(arg0, car, 0);
    D_800DAF18[arg0] = cd_take_next_pack_item();
    mem = cd_take_next_pack_item();
    if (mem != 0) {
    if (D_800D6E8C) {
        gfx_shift_next_picture(1, D_800D6E90 << 6, D_800D6E94 << 8);
    }
    if (last) {
        h = gfx_get_colour_strength();
        gfx_set_colour_strength(0);
        a = gfx_prepare_model_file(mem, gfx_get_scene_root(), 6);
        if (D_800D6E8C && a) {
            gfx_move_model_textures(a, D_800D6E90, D_800D6E94, 0);
        }
        gfx_mark_ghost_model(a);
        gfx_set_colour_strength(h);
    } else {
        a = gfx_prepare_model_file(mem, gfx_get_scene_root(), 0);
        if (D_800D6E8C && a) {
            gfx_move_model_textures(a, D_800D6E90, D_800D6E94, 0);
        }
    }
    gfx_shift_next_picture(0, 0, 0);
    b = gfx_find_node_by_part(a, 5);
    D_800DAF58[arg0].a = a;
    D_800DAF58[arg0].b = b;
    D_800DAF58[arg0].car = paint;
    D_800DAF58[arg0].kind = kind;
    if (race_is_super_special_stage() && !split && arg0 == 1) {
        paint = 0;
    } else if (race_is_championship_finale() || race_get_game_mode() == 4) {
        paint = 0;
    }
    z = D_800DAF48;
    race_get_start_position(arg0, D_800DAF44, D_800DAF38);
    car_place_at_start(a, b, arg0, paint, z, D_800DAF38, 0);
    if (car_get(arg0)->kAC9 < 2) {
        j = 0;
        w = D_800D6E98;
    loop:
 if (*w) {
                if (D_800D6E8C) {
                    gfx_shift_next_picture(1, D_800D6E90 << 6, D_800D6E94 << 8);
                }
                gfx_load_picture(*w, 0x400);
            }
        j++;
        w++;
        if (j < 4) goto loop;
    }
    cd_take_next_pack_item();
    flag = 0;
    if (!demo && !(race_is_time_trial() && race_is_ghost_enabled())) {
        flag = 1;
    }
    if (flag) {
        car_set_damage_enabled(flag, arg0);
        car_prepare_model_shading(((Obj *)a)->p8);
    } else if (race_is_time_trial() && race_is_ghost_enabled() && arg0 == 0) {
        car_prepare_model_shading(((Obj *)a)->p8);
        car_prepare_model_shading(((Obj *)b)->p8);
        car_prepare_part_shading(b);
    }
    if (arg0 < race_get_view_count()) {
        if ((race_get_game_mode() != 0 && race_get_game_mode() != 1) || track_get_stage() == 0 || track_get_stage() == 4 || track_get_stage() == 8 || track_get_stage() == 10) {
            car_clear_tyre_dirt(arg0, 0);
            car_clear_tyre_dirt(arg0, 1);
            car_clear_tyre_dirt(arg0, 2);
            car_clear_tyre_dirt(arg0, 3);
        }
    }
    t = cd_take_next_pack_item();
    if (human) {
        cam_set_cockpit_file(arg0, t);
    }
    rows = cd_take_next_pack_item();
    car_reset_mud();
    if (kind == 0x43 && rows) {
        for (k = 0; k < 11; k++) {
            car_add_mud_area((u8 *)rows + k * 16, (u8 *)rows + (k * 16 + 8));
        }
    }
    sys_resize_memory(D_800DB048, D_800DB04C - D_800DB048);
    if (two) {
        sprintf(D_80054B6C, D_8005B428, car_build_file_path(carId), kind2, mode);
        sprintf(D_80054B6C, D_8005B430, D_80054B6C, D_8005B438);
        D_800DB048 = cd_open_pack(D_80054B6C);
        if (D_800DB048 == 0) {
            return 0;
        }
        D_800DB018[D_800D6E88++] = D_800DB048;
        gfx_load_car_textures(arg0, car, 1);
        cd_take_next_pack_item();
        mem = cd_take_next_pack_item();
        if (mem) {
            c = car_get(arg0);
            if (D_800D6E8C) {
                gfx_shift_next_picture(1, D_800D6E90 << 6, D_800D6E94 << 8);
            }
            a = gfx_prepare_model_file(mem, gfx_get_scene_root(), 0);
            gfx_shift_next_picture(0, 0, 0);
            if (D_800D6E8C && a) {
                gfx_move_model_textures(a, D_800D6E90, D_800D6E94, 0);
            }
            c->w[0] = gfx_find_node_by_part(a, 5);
            c->w[1] = gfx_find_node_by_part(a, 1);
            c->w[2] = gfx_find_node_by_part(a, 2);
            c->w[3] = gfx_find_node_by_part(a, 3);
            c->w[4] = gfx_find_node_by_part(a, 4);
            if (c->w[0]) gfx_move_node_to_parent(c->w[0], c->m);
            if (c->w[1]) gfx_move_node_to_parent(c->w[1], c->m);
            if (c->w[2]) gfx_move_node_to_parent(c->w[2], c->m);
            if (c->w[3]) gfx_move_node_to_parent(c->w[3], c->m);
            if (c->w[4]) gfx_move_node_to_parent(c->w[4], c->m);
        }
        sys_resize_memory(D_800DB048, D_800DB04C - D_800DB048);
    } else {
        Car *e = car_get(arg0);
        e->w[0] = 0;
        e->w[1] = 0;
        e->w[2] = 0;
        e->w[3] = 0;
        e->w[4] = 0;
    }
    if (race_get_game_mode() == 0 || race_get_game_mode() == 1 || race_get_game_mode() == 2 || race_get_game_mode() == 3) {
        gfx_set_car_part_views(arg0);
    }
    return 1;
    }
    }
    return 0;
}
