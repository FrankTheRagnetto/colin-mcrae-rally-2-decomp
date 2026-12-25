/* race_place_starting_grid - Works out where the cars line up: in races with rivals, two columns 8 metres apart with a new car every 5 metres; in head-to-head stages, who takes which of the two lanes, drawn at random or kept from before. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 x, y, z, w; } V;
typedef struct { s32 f0, f4; V3 pos[6]; s32 seg[6]; } Grid;
extern s16 D_80013140[];
typedef struct { s32 n; s32 f4; } Cfg;
extern Cfg D_800E2530;
extern s32 D_800E2548;
extern Grid D_800E2580;
extern s32 D_800E2584;
u8 race_get_game_mode(void);
u8 race_get_view_count(void);
u8 race_is_arcade(void);
u8 race_is_head_to_head_stage(void);
s32 race_get_arcade_grid_place(s32);
s32 rand(void);
s32 trk_get_route_point_count(void);
void trk_get_route_point_position(s32, V *);
s32 math_get_direction_angle(s32, s32);
s32 math_mul_fixed(s32, s32);
static inline s32 isin(s16 a) { return D_80013140[a & 0xFFF] * 4; }
static inline s32 icos(s16 a) { return D_80013140[(a + 0x400) & 0xFFF] * 4; }
void race_place_starting_grid(u8 arg0) {
    V a, b;
    s32 v = 0;
    s32 k;
    s32 mode = 0;
    s32 t, i, d, x, z, sx, cx, zero, len, first;
    s16 ang;
    if (D_800E2530.n == 1) return;
    if (!race_is_arcade() && D_800E2530.n == 2) {
        if (!race_is_head_to_head_stage()) return;
        mode = 1;
    }
    switch (mode) {
    case 0:
        trk_get_route_point_position(trk_get_route_point_count() - 1, &a);
        trk_get_route_point_position(0, &b);
        ang = math_get_direction_angle(b.z - a.z, b.x - a.x) / 360 >> 4;
        sx = math_mul_fixed(0x40000, isin(ang));
        cx = math_mul_fixed(0x40000, icos(ang));
        for (i = 0; i < D_800E2530.n; i++) {
            k = i;
            if (race_get_game_mode() == 5 && D_800E2530.n > 2) k = race_get_arcade_grid_place(i);
            if (race_get_view_count() == 2) k = 1 - i;
            D_800E2580.seg[k] = trk_get_route_point_count() - 1;
            if (D_800E2530.n > 2) d = math_mul_fixed(0x50000, k << 16) - D_800E2530.n * 0x50000;
            else d = -0xA0000;
            t = math_mul_fixed(d, icos(ang));
            z = math_mul_fixed(d, isin(ang));
            if (!(k & 1)) {
                x = t + sx;
                z -= cx;
            } else {
                x = t - sx;
                z += cx;
            }
            D_800E2580.pos[i].z = z + b.z;
            D_800E2580.pos[i].x = x + b.x;
        }
        break;
    case 1:
        zero = 0;
        len = D_800E2548;
        if (arg0) first = D_800E2584;
        else first = rand() < 0x4000;
        D_800E2580.f4 = first;
        D_800E2580.f0 = first;
        for (i = 0; i < 2; i++) {
            switch ((i + first) % 2) {
            case 0: v = zero; break;
            case 1: v = len; break;
            }
            D_800E2580.seg[i] = v;
        }
        break;
    }
}
