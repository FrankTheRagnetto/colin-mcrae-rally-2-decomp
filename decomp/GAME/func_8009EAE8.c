/* ai_prepare_ghost_recording - Gets the recording the ghost car will follow: keeps the one already in memory, or makes an empty one with 4500 entries. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
extern s32 D_800DE3A0;
extern s8 D_800DE3A8;
s32 race_is_arcade(void);
s32 replay_open_stage_recording(s32);
s32 replay_create_recording();

void ai_prepare_ghost_recording(void) {
    D_800DE3A0 = replay_open_stage_recording(0);
    if (D_800DE3A0 == 0) {
        if (race_is_arcade() & 0xFF) {
            D_800DE3A0 = replay_create_recording(1, 0x1194, 1);
        } else {
            D_800DE3A0 = replay_create_recording(1, 0x1194, 0);
        }
        D_800DE3A8 = -1;
    }
    D_800DE3A8 = -1;
}
