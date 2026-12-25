/* snd_switch_throttle_surface_sound - On one particular road surface, changes the tyre sound when the driver presses or releases the throttle. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 p0[0x18]; s16 f18; u8 p1[0x12]; s32 snd; u8 p2[0x80]; u8 on; u8 p3[3]; } T;
typedef struct { u8 p[0x750]; s32 f750; } C;
typedef struct { u8 p[0x2C8]; s32 v[8]; } G;
extern G D_800D7A6C;
extern C *D_800DE5D0[];
extern u8 D_800E1F98[];
extern T D_800E1FA8[];
u8 snd_is_playing(s32);
void snd_stop_effect(s32);
void snd_start_tyre_sample(s32, s32, s32, s32, s32);

void snd_switch_throttle_surface_sound(s32 arg0) {
    T *t = &D_800E1FA8[arg0];

    if (t->f18 == 0x19) {
        if (D_800DE5D0[arg0]->f750 > 0) {
            if (t->on == 0) {
                if (snd_is_playing(t->snd)) {
                    snd_stop_effect(t->snd);
                    t->snd = -1;
                }
                snd_start_tyre_sample(arg0, D_800D7A6C.v[D_800E1F98[arg0]], 4, 0, 0);
                t->on = 1;
            }
        } else if (t->on != 0) {
            if (snd_is_playing(t->snd)) {
                snd_stop_effect(t->snd);
                t->snd = -1;
            }
            snd_start_tyre_sample(arg0, D_800D7A6C.v[D_800E1F98[arg0]] + 0x10000, 4, 0, 0x3542);
            t->on = 0;
        }
    }
}

