/* cam_start_chase_view - Starts one of the outside chase views (near, high or the player's own), loading the player's saved distance, height, tilt and follow speed. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 a, b, c; } P;
typedef struct { s32 v[4]; } VEC;
extern s8 D_800DA6B8[];
u8 race_get_view_count(void);
u8 race_get_current_turn(void);
void save_read_player_custom_camera(VEC *, s16 *, s32 *, s32);
void cam_place_chase_view(P *, void *);
void cam_set_custom_offset(u8, VEC *);
void cam_set_custom_tilt(u8, s16);
void cam_set_custom_follow_time(u8, s32);

void cam_start_chase_view(P *arg0, void *arg1, s8 arg2) {
    VEC v;
    s16 a;
    s32 b;
    u8 id = arg0->b;

    D_800DA6B8[arg0->a] = arg2;
    if (arg0->c >= race_get_view_count()) {
        save_read_player_custom_camera(&v, &a, &b, 0);
    } else {
        save_read_player_custom_camera(&v, &a, &b, arg0->c + race_get_current_turn());
    }
    cam_set_custom_offset(id, &v);
    cam_set_custom_follow_time(id, b);
    cam_set_custom_tilt(id, a);
    cam_place_chase_view(arg0, arg1);
}
