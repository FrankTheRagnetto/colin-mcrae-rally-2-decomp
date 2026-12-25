/* snd_apply_race_volumes - Sets the sound levels for the race from the player's options: menu effects at a quarter and music at 60 percent of the chosen level, and picks the five sounds used by the in-race menus. */
typedef signed char s8; typedef int s32;
s32 snd_get_music_volume(void);
s32 snd_get_effects_volume(void);
s32 math_mul_fixed(s32, s32);
void snd_set_disc_volume(s32);
void menu_set_sounds(s32, s32, s32, s32, s32);
void menu_set_sound_volume(s32);
void menu_set_sounds_enabled(s8);
extern s32 D_800DA388;

void snd_apply_race_volumes(void) {
    s32 t;

    D_800DA388 = -1;
    t = (snd_get_effects_volume() << 0x10) / 100;
    menu_set_sound_volume(t / 4);
    t = (snd_get_music_volume() << 0x10) / 100;
    snd_set_disc_volume(math_mul_fixed(t, 0x9999));
    menu_set_sounds(0x213, 0x20F, 0x210, 0x211, 0x212);
    menu_set_sounds_enabled(1);
}
