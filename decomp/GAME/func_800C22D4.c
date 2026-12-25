/* snd_apply_volume_settings - Turns the player's volume choices into the loudness of engines, tyres, crashes and the co-driver, and decides whether this kind of race must use a simpler sound mix. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
extern u8 D_800E1D24;
u8 race_get_player_count(void);
u8 race_get_game_mode(void);
u8 race_is_taking_turns(void);
s32 snd_get_effects_volume(void);
s32 snd_get_codriver_volume(void);
u8 race_get_view_count(void);
u8 race_is_super_special_stage(void);
s32 math_mul_fixed(s32, s32);
void snd_set_speech_volume(s32);
void snd_set_engine_volume(s32);
void snd_set_crash_volume(s32);
void snd_set_tyre_volume(s32);
void snd_apply_volume_settings(void) {
    if (race_get_game_mode() == 4 || race_get_game_mode() == 5 || race_get_game_mode() == 6 || (race_get_player_count() == 2 && !race_is_taking_turns()) || (race_get_view_count() == 1 && race_is_super_special_stage() && race_get_game_mode() != 3)) {
        D_800E1D24 = 1;
    } else {
        D_800E1D24 = 0;
    }
    snd_set_engine_volume(math_mul_fixed((snd_get_effects_volume() << 16) / 100, 0x4444));
    snd_set_tyre_volume(math_mul_fixed((snd_get_effects_volume() << 16) / 100, 0x6666));
    snd_set_speech_volume(math_mul_fixed((snd_get_codriver_volume() << 16) / 100, 0xE666));
    snd_set_crash_volume(math_mul_fixed((snd_get_effects_volume() << 16) / 100, 0x8888));
}
