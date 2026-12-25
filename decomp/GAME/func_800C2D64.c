/* snd_update_effect_volumes - Keeps the volume of one-off sound effects right as their distance from the camera changes, and forgets those that have ended. */
typedef int s32; typedef unsigned char u8;
extern s32 D_800E1D28;
extern s32 D_800E1D38[];
extern s32 D_800E1D58[];
extern s32 D_800E1D68[];
extern s32 D_800E1D78[];
u8 race_get_view_count(void);
u8 snd_is_playing(s32);
s32 snd_get_distance_volume(s32, s32);
s32 math_mul_fixed(s32, s32);
void snd_set_effect_volume(s32, s32);

void snd_update_effect_volumes(void) {
    s32 i;

    for (i = 0; i < race_get_view_count(); i++) {
        if (D_800E1D38[i] != -1) {
            if (snd_is_playing(D_800E1D38[i])) {
                snd_set_effect_volume(D_800E1D38[i],
                    math_mul_fixed(snd_get_distance_volume(D_800E1D68[i], D_800E1D78[i]),
                                  math_mul_fixed(D_800E1D28, D_800E1D58[i])));
            } else {
                D_800E1D38[i] = -1;
            }
        }
    }
}
