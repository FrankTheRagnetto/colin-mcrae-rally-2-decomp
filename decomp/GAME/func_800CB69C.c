/* race_generate_rival_times - Invents the stage times of the computer rally drivers, from the stage's time table, the weather and some luck; a restart gets the same times again. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 p0[0x2D0]; s32 f2D0; u8 p1[0x3C]; s32 f310; } O;
typedef struct { s32 a, b, c, d; } V4;
extern O *D_800E2B6C;
extern u8 D_800E2B98;
extern s32 D_800E2BA0;
extern V4 D_800FD9C0[];
extern s32 D_800FDA40[];
u8 race_get_player_count(void);
u8 track_get_rally(void);
u8 race_is_head_to_head_stage(void);
s32 race_time_to_hundredths(s32);
s32 rand(void);
void srand(s32);
void race_clear_split_recording_flags(void);
void race_setup_competitors(s32);
void race_clear_stage_results(void);
void race_draw_rival_finish_order(s32 *);
void race_make_rival_split_times(s32 *);
void race_assign_times_to_drivers(void);
void ai_choose_head_to_head_rivals(void);
void race_set_drivers_per_turn(void);
void trk_get_wetness_change(s32 *, s32 *, s32 *, s32 *);

void race_generate_rival_times(u8 arg0) {
    s32 sp10[40];
    s32 spB0[2];
    s32 spB8;
    s32 spBC;
    s32 i;

    if (D_800E2B98 != 0) {
        race_clear_stage_results();
        trk_get_wetness_change(&spB8, &spBC, &spB0[0], &spB0[1]);
        if (track_get_rally() == 3) {
            spB8 = 0;
            spBC = 0;
        }
        if (arg0) {
            D_800E2BA0 = rand();
        }
        srand(D_800E2BA0);
        race_setup_competitors(race_get_player_count());
        race_draw_rival_finish_order(sp10);
        race_make_rival_split_times(sp10);
        race_assign_times_to_drivers();
        if (race_is_head_to_head_stage()) {
            for (i = 0; i < 8; i++) {
                D_800FD9C0[i].b = 0;
                D_800FD9C0[i].d = 0;
            }
            D_800FDA40[0] = race_time_to_hundredths(D_800E2B6C->f2D0);
            D_800FDA40[1] = race_time_to_hundredths(D_800E2B6C->f310);
            ai_choose_head_to_head_rivals();
        } else {
            race_set_drivers_per_turn();
        }
        race_clear_split_recording_flags();
    }
}
