/* snd_update_rival_engines - Plays the engine sound of the two rival cars nearest to the camera, with volume and pitch following their distance, movement and revs. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 m[3][3]; V3 t; } Mtx;
typedef struct { u8 pad0[0x6F0]; Mtx *mtx; u8 pad6F4[0x58]; s32 k74C; u8 pad750[0x10]; s32 k760; } Car;
extern u8 D_800D7590[];
extern s32 D_800D7994;
typedef struct { u8 p[84]; } Cam;
extern Cam D_800DACEC[];
extern Car *D_800DE5D0[];
extern s32 D_800E1C44[];
extern s32 D_800E1C4C, D_800E1CEC;
s32 math_mul_fixed(s32, s32);
u8 race_get_view_count(void);
void snd_set_effect_volume(s32, s32);
s32 snd_play_effect(s32, s32);
void snd_set_effect_pitch(s32, u16);
u8 snd_is_playing(s32);
void math_get_matrix(Mtx *, Mtx *);
void math_get_matrix_position(V3 *, void *);
s32 math_get_vector_length(V3 *);
s16 car_get_count(void);
s32 snd_get_distance_volume(s32, s32);
u16 snd_apply_doppler(s32, s32, u16);
u8 snd_is_in_curve_range(s32, u8 *);
u16 snd_read_pitch_curve(s32, u8 *);
#define SUB(o, a, b) (o)->x = (a)->x - (b)->x; (o)->y = (a)->y - (b)->y; (o)->z = (a)->z - (b)->z
#define VOL math_mul_fixed(snd_get_distance_volume(who, 0), math_mul_fixed(D_800E1C4C, math_mul_fixed(near, D_800D7994)))

void snd_update_rival_engines(void) {
    s32 dist[6];
    V3 a, b, d;
    u8 free[8];
    Mtx m;
    s32 i, j, n, cnt, who, best, near, rpm, view;

    n = 2;
    cnt = car_get_count() - race_get_view_count();
    if (cnt != 0) {
        if (cnt < 2) n = cnt;
        for (i = 0, view = 0; i < cnt; i++) {
            math_get_matrix(&m, D_800DE5D0[i + race_get_view_count()]->mtx);
            math_get_matrix_position(&a, &m);
            math_get_matrix_position(&b, &D_800DACEC[view]);
            SUB(&d, &a, &b);
            dist[i] = math_get_vector_length(&d);
            free[i] = 1;
        }
        for (i = 0; i < n; i++) {
            best = 0x42400000;
            for (j = 0; j < cnt; j++) {
                if (dist[j] < best && free[j]) {
                    best = dist[j];
                    who = j + 1;
                }
            }
            free[who - 1] = 0;
            near = math_mul_fixed(0x10000, snd_get_distance_volume(who, 0));
            rpm = math_mul_fixed(math_mul_fixed(D_800DE5D0[who]->k760, D_800DE5D0[who]->k74C), 0x19640000) >> 16;
            if (rpm < 2000) rpm = 2000;
            if (rpm > 6500) rpm = 6500;
            if (!snd_is_playing(D_800E1C44[i])) D_800E1C44[i] = snd_play_effect(D_800E1CEC + 6, VOL);
            if (snd_is_in_curve_range(rpm, D_800D7590)) {
                snd_set_effect_pitch(D_800E1C44[i], snd_apply_doppler(0, who, snd_read_pitch_curve(rpm, D_800D7590)));
                snd_set_effect_volume(D_800E1C44[i], VOL);
            } else {
                snd_set_effect_volume(D_800E1C44[i], 0);
            }
        }
    }
}
