/* hud_measure_checkpoint_distances - Adds up the length of the road from start to end and notes how far along each checkpoint lies, so the progress bar can be drawn to scale. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 x, y, z, w; } V;
typedef struct { s32 seg, len; } K;
extern K D_800E12C0[];
extern s32 D_800E1498;
u8 race_get_lap_count(void);
u8 race_is_super_special_stage(void);
s32 race_get_timing_point_count(void);
s32 race_get_timing_point_position(s32);
s32 trk_get_route_point_count(void);
void trk_get_route_point_position(s32, V *);
s32 math_vector_length(V *);
s32 hud_measure_checkpoint_distances(void) {
    V a, b, d;
    s32 i, k;
    s32 len, t;
    D_800E1498 = 0;
    len = 0;
    if (race_get_lap_count() != 1) {
        D_800E1498 = race_get_timing_point_count();
        if (D_800E1498 > 12) D_800E1498 = 12;
    } else if (race_is_super_special_stage()) {
        D_800E1498 = race_get_timing_point_count() + 1;
    } else {
        D_800E1498 = race_get_timing_point_count();
    }
    for (i = 0; i < trk_get_route_point_count(); i++) {
        if (i > 0) {
            trk_get_route_point_position(i - 1, &a);
            trk_get_route_point_position(i, &b);
            d.x = b.x - a.x;
            d.y = b.y - a.y;
            d.z = b.z - a.z;
            t = math_vector_length(&d);
        }
    }
    for (i = 0; i < trk_get_route_point_count(); i++) {
        if (i > 0) {
            trk_get_route_point_position(i - 1, &a);
            trk_get_route_point_position(i, &b);
            d.x = b.x - a.x;
            d.y = b.y - a.y;
            d.z = b.z - a.z;
            t = math_vector_length(&d);
            t /= 100;
            len += t;
        }
        for (k = 0; k < D_800E1498; k++) {
            if (race_get_timing_point_position(k) >> 16 == i) {
                D_800E12C0[k].seg = i;
                D_800E12C0[k].len = len;
            }
        }
    }
    if (race_is_super_special_stage()) {
        for (k = D_800E1498 - 1; k < 12; k++) {
            D_800E12C0[k].len = len;
            D_800E12C0[k].seg = trk_get_route_point_count() - 1;
        }
    } else {
        for (k = D_800E1498; k < 12; k++) {
            D_800E12C0[k].len = len;
            D_800E12C0[k].seg = trk_get_route_point_count() - 1;
        }
    }
    return len;
}
