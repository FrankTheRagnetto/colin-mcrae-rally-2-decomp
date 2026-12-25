/* snd_update_tyre_sounds - Each tick updates the sound of a car's tyres on the road: surface under the wheels, sliding, speed and wet weather, with an inside or outside version depending on the view. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
extern u8 D_800E1F98[];
s32 cam_get_view_kind(u8);
void snd_pick_tyre_surface(s32, s32);
void snd_switch_throttle_surface_sound(s32, s32);
void snd_set_tyre_sound_volumes(s32, s32);
u8 snd_is_simple_mix(void);
void snd_update_rain(s32, s32);
void snd_switch_tyre_sounds_for_view(s32, s32);
void snd_vary_tyre_samples(s32, s32);

void snd_update_tyre_sounds(s32 arg0, s32 arg1) {
    if (cam_get_view_kind(arg1) == 1 || cam_get_view_kind(arg1) == 2 || cam_get_view_kind(arg1) == 3) {
        D_800E1F98[arg0] = 0;
    } else {
        D_800E1F98[arg0] = 1;
    }
    snd_pick_tyre_surface(arg0, arg1);
    snd_switch_throttle_surface_sound(arg0, arg1);
    snd_set_tyre_sound_volumes(arg0, arg1);
    if (snd_is_simple_mix() == 0) {
        snd_update_rain(arg0, arg1);
    }
    snd_switch_tyre_sounds_for_view(arg0, arg1);
    snd_vary_tyre_samples(arg0, arg1);
}
