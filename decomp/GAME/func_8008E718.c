/* snd_update_codriver_calls - The co-driver: follows how far the car has got along the stage and reads out the pace notes for the bends coming up, staying quiet if the car is facing the wrong way. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 x0, x4; u32 id : 8; u32 a : 1; u32 b : 1; u32 pad : 22; } Rec;
typedef struct {
    u8 p0[0x3AC];
    V3 dir;
} Car;
typedef struct { u8 p[9]; u8 split; u8 q[2]; } Node;
typedef struct { u8 type; u8 p[7]; } Pl;
typedef struct { s32 n; Pl *pl; } Setup;
extern u8 D_800D6ED8;
extern s32 D_800D6EE0;
extern u8 D_800DB20C[];
extern s32 D_800DB210;
extern u8 D_800DB224;
extern Rec D_800DB228[][5];
extern s32 D_800DB3C0[];
extern s32 D_800DB3C8[];
extern Car *D_800DE5D0[];
s32 math_dot_product(V3 *, V3 *);
u8 race_is_arcade(void);
u8 race_is_super_special_stage(void);
u8 race_has_rival_cars(void);
u8 race_is_time_trial(void);
Setup *race_get_state_table(void);
s32 race_get_clock(void);
void hud_queue_pace_note(s32, s32, s32, s32);
void snd_play_codriver_queue(void);
u8 race_has_codriver(void);
void snd_queue_speech(s32);
u8 car_is_codriver_silenced(s32);
u8 race_is_start_line_crossed_now(s32);
void trk_advance_start_lights(void);
s32 trk_get_car_stage_fraction(Car *);
s32 trk_get_car_route_point(Car *);
s32 trk_get_route_point_count(void);
Node *trk_get_route_point(s32);
void trk_get_route_direction(s32, V3 *);
#define HALF ((s32)((u32)trk_get_route_point_count() >> 1))

static inline s32 split(s32 n) { return trk_get_route_point(n)->split; }
static inline s32 split2(s32 n) { return trk_get_route_point(n + 1)->split; }
static inline void note(s32 a, s32 i) { hud_queue_pace_note(a, trk_get_route_point(i)->split, trk_get_route_point(i + 1)->split, i); }
static inline void note2(s32 a, s32 i, s32 j) { hud_queue_pace_note(a, trk_get_route_point(i)->split, trk_get_route_point(j)->split, i); }

void snd_update_codriver_calls(s32 arg0) {
    V3 v;
    s32 i, k, last, now;

    if (trk_get_route_point_count() == 0) return;
    if (race_is_time_trial() && (race_is_super_special_stage() || race_is_arcade())) {
        if (race_is_start_line_crossed_now(arg0)) D_800DB3C0[arg0] = 0;
    }
    last = D_800DB3C0[arg0];
    now = trk_get_car_route_point(D_800DE5D0[arg0]);
    if (D_800DB224 == 0 && arg0 == 0) {
        trk_advance_start_lights();
        snd_queue_speech(D_800D6EE0 + 0xD);
        D_800DB224 = 1;
    }
    if (race_has_rival_cars()) {
        if (race_get_clock() < 0x5A) D_800DB210 = 0;
        else D_800DB210 = -1;
    }
    snd_play_codriver_queue();
    if (now < last - 12) D_800DB3C0[arg0] = now;
    if (now < last - 1 && (now >= HALF || HALF >= last)) {
        trk_get_route_direction(now, &v);
        if (math_dot_product(&D_800DE5D0[arg0]->dir, &v) < -0x8000) {
            D_800DB20C[arg0] = 1;
            D_800DB3C8[arg0] = now;
        }
    }
    if (now > HALF && last < HALF) {
        last = now;
        D_800DB3C8[arg0] = now;
        D_800DB3C0[arg0] = now;
    }
    if (D_800DB20C[arg0]) {
        trk_get_route_direction(now, &v);
        if (math_dot_product(&D_800DE5D0[arg0]->dir, &v) > 0x3333) D_800DB20C[arg0] = 0;
    }
    if (D_800DB3C8[arg0] < now) D_800DB20C[arg0] = 0;
    D_800D6ED8 = 0;
    for (i = D_800DB3C0[arg0] + 1; i <= D_800DB3C0[arg0] + 6; i++) {
        if (i < trk_get_route_point_count()) {
            if (trk_get_route_point(i)->split != 0xFF) D_800D6ED8 = 1;
        } else {
            D_800D6ED8 = 1;
        }
    }
    if (race_get_state_table()->pl[arg0].type == 7) D_800D6ED8 = 1;
    if (D_800DB228[arg0][1].a) D_800D6ED8 = 1;
    if (!car_is_codriver_silenced(arg0) && race_get_state_table()->pl[arg0].type == 6
        && (!race_is_super_special_stage() || trk_get_car_stage_fraction(D_800DE5D0[arg0]) <= 0xFFFF) && D_800DB3C0[arg0] < now) {
        for (i = last + 1; i <= now; i++) {
            if (trk_get_route_point(i)->split != 0xFF && race_has_codriver() && !car_is_codriver_silenced(arg0)) {
                if (i <= 0) {
                    hud_queue_pace_note(arg0, trk_get_route_point(i)->split, trk_get_route_point(i + 1)->split, i);
                } else if (trk_get_route_point(i - 1)->split == 0xFF) {
                    hud_queue_pace_note(arg0, trk_get_route_point(i)->split, trk_get_route_point(i + 1)->split, i);
                }
            }
        }
        D_800DB3C0[arg0] = now;
    }
    if (D_800DB3C8[arg0] > now) D_800DB3C8[arg0] = now;
    if (D_800DB3C8[arg0] + 6 < now) D_800DB3C8[arg0] = now - 6;
    if (race_has_codriver() && D_800DB228[arg0][0].a) {
        if (D_800DB228[arg0][0].id != 0x19 || D_800D6ED8) D_800DB228[arg0][0].id--;
        if (D_800DB228[arg0][0].id == 0) {
            for (k = 0; k < 4; k++) D_800DB228[arg0][k] = D_800DB228[arg0][k + 1];
            D_800DB228[arg0][4].x0 = 0;
            D_800DB228[arg0][4].x4 = 0;
            D_800DB228[arg0][4].a = 0;
            D_800DB228[arg0][4].b = 0;
            D_800DB228[arg0][4].id = 0;
        }
    }
}
