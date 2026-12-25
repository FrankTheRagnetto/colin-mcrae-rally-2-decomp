/* snd_set_up_menu_sounds - Chooses which sound plays for moving, confirming, going back and changing a value in the menus, and sets the effects and music volumes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern s32 D_800A3D74; extern s32 D_800A3D78; s32 snd_get_effects_volume(); s32 snd_get_music_volume(); void menu_set_sound_volume(s32); void snd_set_disc_volume(s32);void menu_set_sounds(s32, s32, s32, s32, s32);
void snd_set_up_menu_sounds(void) { s32 a; D_800A3D78 = -1; a = (snd_get_effects_volume() << 16) / 100; a /= 4; menu_set_sound_volume(a); snd_set_disc_volume((snd_get_music_volume() << 16) / 100); menu_set_sounds(D_800A3D74 + 6, D_800A3D74, D_800A3D74 + 1, D_800A3D74 + 4, D_800A3D74 + 5); menu_set_sounds_enabled(1); }
