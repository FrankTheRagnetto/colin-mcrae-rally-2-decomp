/* trk_apply_draw_distance_mark - As a car passes marked points of the route, changes how far the stage is drawn, from 80 to 200 metres; fixed at 80 on a split screen and left alone at night. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 a, b; u32 lo : 2; u32 front : 3; u32 rear : 3; } R;
u8 race_get_view_count(void);
R *trk_get_route_point(s32);
s32 race_is_shared_results_stage(void);
u8 race_is_taking_turns(void);
u16 track_get_start_time_of_day(void);
u16 trk_get_end_time_of_day(void);
u8 track_get_stage(void);
u8 *trk_get_stage_fog_flag(u8);
void cam_set_draw_distance(u8, s32);

void trk_apply_draw_distance_mark(u8 arg0, s32 arg1, s32 arg2) {
    R *r;
    u8 n;
    u8 last;
    u8 near;

    if (arg0 < race_get_view_count()) {
        r = trk_get_route_point(arg1);
        if (arg2 < 0) {
            n = r->rear;
        } else {
            n = r->front;
        }
        if (n != 0) {
            last = 0;
            if (race_get_view_count() >= 2 && race_is_shared_results_stage() == 0) {
                last = race_is_taking_turns() == 0;
            }
            near = 0;
            if (track_get_start_time_of_day() >= 0x834 || trk_get_end_time_of_day() >= 0x834) {
                near = 1;
            }
            if (last) {
                cam_set_draw_distance(arg0, 0x500000);
            } else if (!near) {
                if (*trk_get_stage_fog_flag(track_get_stage()) == 0) {
                    cam_set_draw_distance(arg0, n == 1 ? 0x500000 : n == 2 ? 0x640000 : n == 3 ? 0x780000 : n == 5 ? 0xC80000 : 0x960000);
                }
            }
        }
    }
}
