/* menu_apply_sound_options - While the sound page of the pause menu is open, applies the volumes as the player changes them, so the music can be heard at the new level. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 a[7]; u8 v; u8 b[12]; } I;
typedef struct { u8 pad[0x14]; I item[1]; } A;
void snd_set_music_volume(s32);
s32 snd_get_music_volume(void);
void snd_set_effects_volume(s32);
s32 snd_get_effects_volume(void);
void snd_set_codriver_volume(s32);
void snd_set_stereo_option(s32);
void snd_set_disc_volume(s32);
s32 menu_find_line_index(void *, s32);
void menu_set_sound_volume(s32);
u8 race_has_codriver(void);
s32 math_mul_fixed(s32, s32);

void menu_apply_sound_options(A *arg0) {
    s32 t;

    snd_set_music_volume(arg0->item[menu_find_line_index(arg0, 0)].v * 10);
    snd_set_effects_volume(arg0->item[menu_find_line_index(arg0, 1)].v * 10);
    if (race_has_codriver()) {
        snd_set_codriver_volume(arg0->item[menu_find_line_index(arg0, 2)].v * 10);
    }
    snd_set_stereo_option(arg0->item[menu_find_line_index(arg0, 3)].v);
    t = (snd_get_effects_volume() << 16) / 100;
    menu_set_sound_volume(t / 4);
    t = (snd_get_music_volume() << 16) / 100;
    snd_set_disc_volume(math_mul_fixed(t, 0x9999));
}
