/* snd_setup_service_menu_sounds - Gets the sound of the service area ready: effects at a quarter of the player's volume, music at the chosen volume, and which noise each menu action makes. */
typedef signed char s8; typedef int s32;
extern s32 D_8007D5E4;
extern s32 D_8007D5E8;
s32 snd_get_music_volume(void);
s32 snd_get_effects_volume(void);
void snd_set_disc_volume(s32);
void menu_set_sounds(s32, s32, s32, s32, s32);
void menu_set_sound_volume(s32);
void menu_set_sounds_enabled(s8);

void snd_setup_service_menu_sounds(void) {
    s32 v;

    D_8007D5E8 = -1;
    v = (snd_get_effects_volume() << 0x10) / 100;
    v /= 4;
    menu_set_sound_volume(v);
    snd_set_disc_volume((snd_get_music_volume() << 0x10) / 100);
    menu_set_sounds(D_8007D5E4 + 6, D_8007D5E4, D_8007D5E4 + 1, D_8007D5E4 + 4, D_8007D5E4 + 5);
    menu_set_sounds_enabled(1);
}
