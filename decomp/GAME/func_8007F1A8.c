/* car_create_all - Creates every car in the race: counts players, rivals and the ghost, clears the car records, loads each car, then resets damage and tyre dirt; stops if one fails to load. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x0, x4, x8, xC; } Rec;
extern s32 D_800DAF18[];
extern Rec D_800DAF58[];
extern s32 D_800DB018[];
u8 race_is_ghost_enabled(void);
u8 race_get_rival_count(void);
u8 race_get_view_count(void);
u8 race_has_opponents_on_track(void);
u8 race_has_rival_cars(void);
u8 race_is_time_trial(void);
void gfx_clear_screen_textures(void);
void gfx_clear_particles(void);
void car_load_aerial_data(s16 *, s16);
void car_alloc_panels_and_aerials(s32);
void cam_clear_cockpit_files(void);
u8 race_get_car_count(void);
u8 car_load_model(s32);
s32 car_free_models(void);
void car_update_model_matrices(void *);
void car_set_physics_rate(s32);
void car_init_damage(s32, s32, void *, s16);
void car_clear_all_damage_history(void);
void car_clear_damage_records(s32, s32);
void ai_setup_ghost_car(void *);
void *car_get(s32);
void car_clear_records(s32, s32);
void car_reset_wheel_rotation(s32, s32);
void car_stub_setup_leftover(void);
s16 car_get_count(void);
void *car_get_active_list(void);
void car_alloc_records(s32);
void gfx_set_effect_step(s32);
void gfx_alloc_car_shadows(s32);
void trk_set_cars_start_route_point(void);
void gfx_alloc_weather(s32);

s32 car_create_all(void) {
    s32 i, n;

    gfx_clear_screen_textures();
    if (race_has_rival_cars()) {
        i = race_get_rival_count() + race_get_view_count();
    } else {
        i = race_get_car_count();
    }
    if (race_is_time_trial() && race_is_ghost_enabled()) {
        i++;
    }
    n = i;
    for (i = 5; i >= 0; i--) {
        D_800DAF18[i] = 0;
    }
    car_alloc_records(n);
    car_alloc_damage_memory(n);
    car_alloc_panels_and_aerials(n);
    gfx_alloc_car_shadows(n);
    gfx_alloc_weather(n);
    cam_clear_cockpit_files();
    for (i = 0; i < 12; i++) {
        D_800DAF58[i].x8 = 0;
        D_800DAF58[i].x4 = 0;
        D_800DB018[i] = 0;
    }
    car_clear_records(0, n);
    car_reset_wheel_rotation(0, n);
    car_set_physics_rate(0x1E0000);
    gfx_set_effect_step(0x1E0000);
    car_stub_setup_leftover();
    if (race_has_opponents_on_track()) {
        race_place_starting_grid(0);
    }
    for (i = 0; i < n; i++) {
        if (!car_load_model(i)) {
            return 0;
        }
        trk_find_car_start_route_point(car_get(i));
    }
    if (race_has_opponents_on_track()) {
        trk_set_cars_start_route_point();
    }
    sys_register_cleanup(car_free_models, 0);
    car_init_lists_and_pads(n);
    car_load_aerial_data(car_get_active_list(), car_get_count());
    car_clear_loose_panels();
    car_clear_damage_records(0, n);
    car_clear_all_damage_history();
    car_init_damage(0, 0, car_get_active_list(), car_get_count());
    car_reset_tyre_dirt(0, 0, race_get_view_count());
    gfx_clear_particles();
    for (i = 0; i < n; i++) {
        car_update_model_matrices(car_get(i));
    }
    if (race_is_time_trial() && race_is_ghost_enabled()) {
        ai_setup_ghost_car(car_get(n - 1));
    }
    return 1;
}
