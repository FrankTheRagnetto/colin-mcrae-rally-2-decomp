/* menu_resume_race - Closes the pause menu and lets the race go on, bringing the music back to its race volume. */
typedef unsigned char u8; typedef int s32;
extern u8 D_800D6B48;
extern u8 D_800D6B78;
void cam_set_sway(s32, u8);
s32 snd_get_music_volume(void);
void snd_set_disc_volume(s32);
s32 math_mul_fixed(s32, s32);

void menu_resume_race(void) {
    cam_set_sway(D_800D6B78, 0);
    snd_set_disc_volume(math_mul_fixed((snd_get_music_volume() << 16) / 100, 0x9999));
    D_800D6B48 = 0;
}
