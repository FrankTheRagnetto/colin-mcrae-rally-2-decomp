/* cam_change_view - Changes a player's view to another kind or another car, either cutting at once or gliding over 15 ticks; refused while a glide is running or if that view is not available. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 f0, f1, f2, f3; s32 f4; u8 pad[0x48]; s32 f50; } Rec;
typedef struct { u8 pad[0x2A4]; s32 f2A4; } Car;
extern u8 D_800DAA40[];
extern Rec D_800DAA54[];
extern s32 D_800DACCC[];
extern u8 D_800DACD4[];
extern Car *D_800DE5D0[];
u16 track_get_start_time_of_day(void);
u16 trk_get_end_time_of_day(void);
void gfx_set_car_visibility(u8, u8, u8, u8);
void cam_start_view(Rec *, s32, s32);
void cam_update_follow_pose(u8);
s32 cam_get_view_kind(u8);
void cam_set_draw_distance(u8, s32);
u8 cam_is_view_available(u8, s32);
void cam_leave_view(Rec *, Rec *);
void cam_prepare_next_view(Rec *, Rec *);
void cam_hide_cockpit(Rec *, Rec *);
void cam_enter_view(Rec *, Rec *);
void cam_finish_leaving_view(Rec *);
s32 cam_find_nearest_trackside(s32 *);

void cam_change_view(u8 arg0, s32 arg1, s32 arg2, u8 arg3, u8 arg4) {
    u8 ok, cur, oth;
    s32 n;
    Rec *o, *c, *b;

    n = cam_get_view_kind(arg0);
    ok = n != 8 && cam_is_view_available(arg0, arg1) != 0;
    cam_update_follow_pose(arg0);
    if (ok) {
        cur = D_800DACD4[arg0] + arg0 * 2;
        oth = arg0 * 2 + 1 - D_800DACD4[arg0];
        if (track_get_start_time_of_day() >= 0x834 || trk_get_end_time_of_day() >= 0x834) {
            if (arg1 == 7) {
                cam_set_draw_distance(arg0, 0x640000);
            } else {
                cam_set_draw_distance(arg0, 0x500000);
            }
        }
        arg4 = arg4 && arg1 != 3 && D_800DAA54[cur].f4 != 3;
        if (arg1 == 7 && arg2 == 0xFFFF) {
            arg2 = cam_find_nearest_trackside(&D_800DE5D0[arg0]->f2A4);
        }
        b = D_800DAA54;
        o = &b[oth];
        o->f4 = arg1;
        if (o->f2 != arg3) {
            gfx_set_car_visibility(o->f2, o->f1, 1, 1);
            gfx_set_car_visibility(arg3, o->f1, 1, 1);
        }
        o->f2 = arg3;
        c = &b[cur];
        cam_leave_view(c, o);
        cam_prepare_next_view(o, c);
        cam_start_view(o, arg1, arg2);
        o->f50 = 0;
        if (arg4) {
            D_800DACCC[arg0] = 0xF0000;
        } else {
            cam_hide_cockpit(c, o);
            cam_enter_view(o, c);
            cam_finish_leaving_view(c);
            D_800DACD4[arg0] = 1 - D_800DACD4[arg0];
            D_800DAA40[arg0] = 1;
        }
    }
}
