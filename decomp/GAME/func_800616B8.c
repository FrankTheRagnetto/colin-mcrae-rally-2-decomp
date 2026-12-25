/* menu_close_sound_options - When the sound page of the pause menu closes, keeps the new volumes or puts the old ones back if the player cancelled, and silences the music again because the race is still paused. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad[11]; u8 v; u8 pad2[8]; } E;
typedef struct { u8 pad[16]; E e[1]; } S;
extern s32 D_800DA240;
extern s32 D_800DA244;
extern s32 D_800DA248;
extern u8 D_800DA24C;
s32 menu_find_line_index(S *, s32);
s32 race_has_codriver(void);
void snd_set_music_volume(s32);
void snd_set_effects_volume(s32);
void snd_set_codriver_volume(s32);
void snd_set_stereo_option(u8);
s32 snd_get_effects_volume(void);
void menu_set_sound_volume(s32);
void snd_set_disc_volume(s32);
void snd_apply_volume_settings(void);
void menu_close_sound_options(S *arg0, u8 arg1) {
    s32 t;
    if (arg1) {
        snd_set_music_volume(D_800DA240);
        snd_set_effects_volume(D_800DA244);
        snd_set_codriver_volume(D_800DA248);
        snd_set_stereo_option(D_800DA24C);
    } else {
        snd_set_music_volume(arg0->e[menu_find_line_index(arg0, 0)].v * 0xA);
        snd_set_effects_volume(arg0->e[menu_find_line_index(arg0, 1)].v * 0xA);
        if (race_has_codriver() & 0xFF) {
            snd_set_codriver_volume(arg0->e[menu_find_line_index(arg0, 2)].v * 0xA);
        }
        snd_set_stereo_option(arg0->e[menu_find_line_index(arg0, 3)].v);
    }
    t = (snd_get_effects_volume() << 0x10) / 100;
    t = t / 4;
    menu_set_sound_volume(t);
    snd_set_disc_volume(0);
    snd_apply_volume_settings();
}
