/* gfx_reset_weather_changes - At the start of a race, sets up the three gradual changes along the route (sky, falling rain or snow, road wetness) and puts every view and car at their starting values. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 f0, t0, r0, l0, h0, f1, t1, r1, l1, h1, f2, t2, r2, l2, h2; } Ramps;
typedef struct { s32 x0, x4, x8, xC, x10, x14; u8 b18; u8 pad[3]; } A;
typedef struct { s32 x0, x4; u8 pad8[0x64]; s32 x6C, x70; u8 pad74[8]; } B;
typedef struct { s32 x0, x4, x8; } C;
extern u8 D_800D8D9C;
extern void *D_800DE5D0[];
extern Ramps D_800E3CD0;
extern C *D_800E3D30;
extern s32 D_800E3F74, D_800E41D8, D_800E4204, D_800E4208, D_800E4228, D_800E424C, D_800E4250;
extern A *D_800E4224;
extern B *D_800E422C;
extern u8 D_800E4258;
s32 math_mul_fixed(s32, s32);
s32 math_reciprocal_fixed(s32);
s32 *track_get_stage_weather(u8);
u16 track_get_start_time_of_day(void);
u16 trk_get_end_time_of_day(void);
u8 track_is_night(void);
u8 track_get_stage(void);
u8 race_get_view_count(void);
u8 race_get_car_count(void);
void car_update_surface_grip(void *, s32);
void car_snap_surface_smoothing(void *);
s32 trk_get_route_point_count(void);
u8 trk_is_loop_stage(void);
s32 trk_get_wetness_at_car(void *);
void gfx_set_rain_amount(s32, s32);

#define RAMP(k, from, to, lo, hi) \
    D_800E3CD0.f##k = from; \
    D_800E3CD0.t##k = to; \
    D_800E3CD0.l##k = lo; \
    D_800E3CD0.h##k = hi; \
    D_800E3CD0.r##k = (hi - lo) << 16; \
    if (D_800E3CD0.r##k > 0) D_800E3CD0.r##k = math_reciprocal_fixed(D_800E3CD0.r##k); \
    D_800E3CD0.r##k = math_mul_fixed(D_800E3CD0.r##k, D_800E3CD0.t##k - D_800E3CD0.f##k);

static inline void initA(s32 from, s32 to, s32 lo, s32 hi) {
    s32 i;

    RAMP(2, from, to, lo, hi);
    for (i = 0; i < D_800D8D9C; i++) {
        A *p = &D_800E4224[i];
        p->x0 = p->x4 = 0;
        p->x8 = D_800E3CD0.f2; p->xC = 0; p->x10 = p->x8; p->b18 = 1;
    }
}

static inline void initB(s32 from, s32 to, s32 lo, s32 hi, s32 start) {
    s32 i;

    RAMP(0, from, to, lo, hi);
    if (!track_is_night()) D_800E4258 = race_get_view_count(); else D_800E4258 = race_get_car_count();
    for (i = 0; i < D_800E4258; i++) {
        B *p = &D_800E422C[i];
        p->x0 = p->x4 = start;
        p->x6C = p->x70 = 0;
        gfx_set_rain_amount(from, i);
    }
}

static inline void initC(s32 from, s32 to, s32 lo, s32 hi) {
    s32 i;

    RAMP(1, from, to, lo, hi);
    for (i = 0; i < D_800D8D9C; i++) {
        C *p = &D_800E3D30[i];
        p->x0 = p->x4 = 0;
        p->x8 = D_800E3CD0.f1;
        car_update_surface_grip(D_800DE5D0[i], trk_get_wetness_at_car(D_800DE5D0[i]));
        car_snap_surface_smoothing(D_800DE5D0[i]);
    }
}

void gfx_reset_weather_changes(void) {
    s32 *p;
    u16 a;

    p = track_get_stage_weather(track_get_stage());
    a = track_get_start_time_of_day();
    if ((a != trk_get_end_time_of_day() || p[0] != p[1]) && !trk_is_loop_stage()) {
        initA(0, 0x10000, 1, trk_get_route_point_count() - 1);
    } else {
        initA(0, 0, 0, 0);
    }
    initB(D_800E41D8, D_800E3F74, D_800E424C, D_800E4250, D_800E4228);
    initC(D_800E4204, D_800E4208, D_800E424C, D_800E4250);
}
