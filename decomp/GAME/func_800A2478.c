/* car_run_physics_step - Moves every car by one step: records or replays controls, works out engine, grip and suspension, handles knocks and crashes, turns the wheels, moves body parts and shakes the pad. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D7064;
extern s16 D_800DE5CC;
extern s16 D_800DE828;
extern M2C_UNK D_800DE840;
extern M2C_UNK D_800DE84C;
extern M2C_UNK D_800DE858;
extern s16 D_800DE864;

void car_run_physics_step(void) {
    car_sort_by_physics_detail();
    replay_record_step();
    replay_play_all();
    car_compute_forces(D_800D7064, &D_800DE84C, D_800DE828);
    if (D_800DE5CC > 0) {
        ai_run_rival_physics(D_800D7064, &D_800DE840, D_800DE5CC);
    }
    car_run_collisions(D_800D7064, &D_800DE858, D_800DE864);
    trk_move_knocked_objects();
    car_finish_step(D_800D7064, &D_800DE84C, D_800DE828);
    if (D_800DE5CC > 0) {
        ai_finish_rival_step(D_800D7064, &D_800DE840, D_800DE5CC);
    }
    car_spin_wheels();
    car_place_body_and_wheels(&D_800DE858, D_800DE864);
    car_update_loose_parts(D_800D7064, &D_800DE858, D_800DE864);
    car_check_ground_impacts(D_800D7064, &D_800DE84C, D_800DE828);
    pad_vibrate_on_road_surface(0);
}
