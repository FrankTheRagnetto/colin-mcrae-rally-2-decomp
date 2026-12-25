/* snd_apply_menu_music_volume - Applies the player's music volume to the music now playing in the menus. */
typedef int s32;
s32 snd_get_music_volume(void);
void snd_set_disc_volume(s32);

void snd_apply_menu_music_volume(void) {
    snd_set_disc_volume((snd_get_music_volume() << 16) / 100);
}
