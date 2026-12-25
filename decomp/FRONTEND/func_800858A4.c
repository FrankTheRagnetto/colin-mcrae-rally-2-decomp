/* menu_apply_main_sound_options - While the sound page of the options menu is open, applies the sliders at once so the player hears the new volumes. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad0[0x13]; u8 value; } Item;
typedef struct { u8 pad0[8]; Item item[4]; } Menu;
void snd_set_music_volume(s32);
void snd_set_effects_volume(s32);
void snd_set_codriver_volume(s32);
void snd_set_stereo_option(s32);
s32 snd_get_effects_volume(void);
void menu_set_sound_volume(s32);
void snd_apply_menu_music_volume(void);

void menu_apply_main_sound_options(Menu *arg0) {
    s32 v;

    snd_set_music_volume(arg0->item[0].value * 10);
    snd_set_effects_volume(arg0->item[1].value * 10);
    snd_set_codriver_volume(arg0->item[2].value * 10);
    snd_set_stereo_option(arg0->item[3].value);
    v = (snd_get_effects_volume() << 16) / 100;
    v = v / 4;
    menu_set_sound_volume(v);
    snd_apply_menu_music_volume();
}
