/* gfx_update_weather - Moves the weather on by one step: wind gusts, lightning, how heavily it rains or snows at this point of the route, the drops in the air, and the clouds drifting with the wind. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 st, st2; u8 pad[0x64]; u32 x6C; u32 x70; u8 p2[8]; } S;
typedef struct { u8 pad[0x14]; s32 x14; u8 p2[4]; } P;
typedef struct { s32 lo, hi, k; u32 a, b; } R;
typedef struct { s32 x, y, z, w; } V;
extern s16 D_80013140[];
extern s32 D_800DE5D0[];
extern R D_800E3CD0;
extern P *D_800E4224;
extern S *D_800E422C;
extern u8 D_800E4258;
s32 math_mul_fixed(s32, s32);
u8 cam_get_watched_car(u8);
u8 trk_is_loop_stage(void);
u8 track_is_night(void);
void cam_get_heading(s16 *, u8);
s32 trk_get_car_route_point(s32);
void gfx_update_view_light_blend(P *, s32);
void gfx_set_rain_amount(s32, s32);
void gfx_switch_rain(S *, s32);
void gfx_get_wind_push(V *);
void gfx_move_precipitation(s32, S *, s32);
void gfx_update_wind_gusts(void);
void gfx_update_lightning(void);

static inline s32 look(u32 v) {
    if (v <= D_800E3CD0.a) {
        return D_800E3CD0.lo;
    } else if (v >= D_800E3CD0.b) {
        return D_800E3CD0.hi;
    }
    return math_mul_fixed((v - D_800E3CD0.a) << 16, D_800E3CD0.k) + D_800E3CD0.lo;
}

void gfx_update_weather(void) {
    V a, b;
    s16 ang;
    s32 i;

    gfx_update_wind_gusts();
    gfx_update_lightning();
    for (i = 0; i < D_800E4258; i++) {
        S *s = &D_800E422C[i];
        P *p = &D_800E4224[i];
        s32 t, u;
        if (!trk_is_loop_stage()) {
            if (!track_is_night()) {
                s->x6C = trk_get_car_route_point(D_800DE5D0[cam_get_watched_car(i)]);
            } else {
                s->x6C = trk_get_car_route_point(D_800DE5D0[i]);
            }
            if (s->x6C != s->x70) {
                s->x70 = s->x6C;
                gfx_set_rain_amount(look(s->x6C), i);
            }
        }
        gfx_update_view_light_blend(p, i);
        cam_get_heading(&ang, i);
        a.x = -(D_80013140[ang & 0xFFF] * 4);
        a.y = 0;
        a.z = D_80013140[(ang + 0x400) & 0xFFF] * 4;
        gfx_get_wind_push(&b);
        t = math_mul_fixed(a.x, b.x);
        u = math_mul_fixed(a.y, b.y);
        p->x14 += math_mul_fixed(0xF5C, t + u + math_mul_fixed(a.z, b.z));
        if (p->x14 > 0x1680000) {
            p->x14 -= 0x1680000;
        } else if (p->x14 < 0) {
            p->x14 += 0x1680000;
        }
        if ((u32)(s->st - 1) < 2) {
            gfx_move_precipitation(1, s, i);
        }
        gfx_switch_rain(s, i);
    }
}
