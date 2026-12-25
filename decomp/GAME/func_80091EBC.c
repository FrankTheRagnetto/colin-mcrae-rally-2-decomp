/* trk_load_pace_notes - Takes the stage's pace notes out of the stage file and resets the co-driver. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D6EDC;
extern s32 D_800DB3BC;
extern M2C_UNK snd_free_race_speech;

void trk_load_pace_notes(void) {
    s32 temp_v0;

    sys_register_cleanup(&snd_free_race_speech, 0);
    snd_reset_codriver();
    temp_v0 = cd_take_next_pack_item();
    D_800DB3BC = temp_v0;
    if (temp_v0 != 0) {
        D_800D6EDC = temp_v0;
    }
}
