/* car_reset_for_new_run - Puts cars back to a fresh start for a new run or a replay: wipes their records but keeps their models, then sets up position, damage, tyre dirt and wheels again. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct {
    u8 pad0[0x6D8]; s32 x6D8, x6DC; s32 x6E0[6]; s32 x6F8; s32 x6FC[4]; u8 pad70C[0x3AF]; u8 xABB; u8 padABC[0x60]; u8 xB1C; u8 padB1D[3];
} Car;
typedef struct { s16 a, b, c, d; } Q;
extern Car *D_800D7064;
extern s16 D_800DE440[];
extern u8 D_800DE450[];
extern u8 D_800DE458[];
extern s32 D_800DE460[];
extern s32 D_800DE480[];
extern s32 D_800DE4A0[];
extern s32 D_800DE4C0[][4];
extern s32 D_800DE520[][4];
extern Q D_800DE580[];
extern void *D_800DE5D0[];
void sys_fill_memory(void *, s32, s32);
u8 race_get_game_mode(void);
u8 race_get_view_count(void);
u8 race_has_rival_cars(void);
u8 race_is_head_to_head_stage(void);
void gfx_clear_particles(void);
void car_clean_off_mud(void);
s32 car_get_start_position(s32);
s32 car_get_start_rotation(s32);
void car_place_at_start(s32, s32, s32, s32, s32, s32, u8);
void car_update_model_matrices(void *);
void car_init_damage(s32, u8, s16 *, s16);
void car_clear_damage_records(s32, s32);
void car_place_body_and_wheels(s16 *, s16);
void car_reset_tyre_dirt(s32, u8, u8);
void trk_reset_car_route_progress(s32);

static inline void clearCars(s32 arg0, s32 arg1) {
    s32 i;

    for (i = arg0; i < arg0 + arg1; i++) {
        sys_fill_memory(&D_800D7064[i], 0, sizeof(Car));
    }
}

static inline void clearQ(s32 arg0, s32 arg1) {
    s32 i;

    for (i = arg0; i < arg0 + arg1; i++) {
        D_800DE580[i].a = 0;
        D_800DE580[i].b = 0;
        D_800DE580[i].c = 0;
        D_800DE580[i].d = 0;
    }
}

void car_reset_for_new_run(s32 arg0, s32 arg1, u8 arg2) {
    s32 i, j;

    for (i = 0; i < arg1; i++) {
        D_800DE440[i] = arg0 + i;
    }
    for (i = arg0; i < arg0 + arg1; i++) {
        D_800DE460[i] = D_800D7064[i].x6D8;
        D_800DE480[i] = D_800D7064[i].x6DC;
        D_800DE450[i] = D_800D7064[i].xABB;
        D_800DE4A0[i] = D_800D7064[i].x6F8;
        for (j = 0; j < 4; j++) {
            D_800DE520[i][j] = D_800D7064[i].x6FC[j];
            D_800DE4C0[i][j] = D_800D7064[i].x6E0[j];
        }
        D_800DE458[i] = D_800D7064[i].xB1C;
        if (race_get_game_mode() == 4) {
            D_800DE450[i] = 0;
        }
    }
    clearCars(arg0, arg1);
    clearQ(arg0, arg1);
    for (i = arg0; i < arg0 + arg1; i++) {
        D_800D7064[i].x6D8 = D_800DE460[i];
        D_800D7064[i].x6DC = D_800DE480[i];
        D_800D7064[i].x6F8 = D_800DE4A0[i];
        for (j = 0; j < 4; j++) {
            D_800D7064[i].x6FC[j] = D_800DE520[i][j];
            D_800D7064[i].x6E0[j] = D_800DE4C0[i][j];
        }
        D_800D7064[i].xB1C = D_800DE458[i];
    }
    for (i = arg0; i < arg0 + arg1; i++) {
        car_place_at_start(D_800DE460[i], D_800DE480[i], i, D_800DE450[i], car_get_start_rotation(i), car_get_start_position(i), 1);
    }
    car_clear_damage_records(arg0, arg1);
    car_init_damage(1, arg2, D_800DE440, arg1);
    car_reset_tyre_dirt(1, arg2, race_get_view_count());
    car_clean_off_mud();
    gfx_clear_particles();
    for (i = arg0; i < arg0 + arg1; i++) {
        car_update_model_matrices(D_800DE5D0[i]);
    }
    if (!race_has_rival_cars() && !race_is_head_to_head_stage()) {
        for (i = arg0; i < arg0 + arg1; i++) {
            trk_reset_car_route_progress(i);
        }
    }
    car_place_body_and_wheels(D_800DE440, arg1);
}
