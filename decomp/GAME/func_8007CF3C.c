/* cam_reset_draw_distance - Puts the drawing distance back to normal: 150 metres, or 80 metres in the dark (from nine in the evening) and when the screen is split. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
extern s32 D_800DACB4[];
u8 race_get_view_count(void);
u8 race_is_shared_results_stage(void);
u8 race_is_taking_turns(void);
u16 track_get_start_time_of_day(void);
u16 trk_get_end_time_of_day(void);

void cam_reset_draw_distance(s32 arg0) {
    u8 a = 0; u8 b = 0;

    if (race_get_view_count() >= 2 && !race_is_shared_results_stage()) {
        a = race_is_taking_turns() == 0;
    }
    b = 0;
    if (track_get_start_time_of_day() >= 0x834 || trk_get_end_time_of_day() >= 0x834) {
        b = 1;
    }
    if (b || a) {
        D_800DACB4[arg0] = 0x500000;
    } else {
        D_800DACB4[arg0] = 0x960000;
    }
}

