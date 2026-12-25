/* replay_unpack_stage_recordings - Picks the ready-made runs out of the stage's file: one for time trial or the demo, or a pair chosen by difficulty or challenge setting for the super special stage. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
extern s32 D_800E154C[2];
extern s32 D_800E1554;
u8 race_get_game_mode(void);
u8 race_get_difficulty(void);
u8 race_get_knockout_computer_level(void);
s32 sys_copy_memory();
s32 sys_is_attract_demo(void);
s32 race_is_super_special_stage(void);
s32 cd_get_pack_item_size(void);
s32 cd_take_next_pack_item(void);

void replay_unpack_stage_recordings(void) {
    s32 p[6];
    s32 n[6];
    s32 i, t, j;

    for (i = 0; i < 6; i++) {
        p[i] = cd_take_next_pack_item();
        n[i] = cd_get_pack_item_size();
    }
    D_800E1554 = p[0];
    if (race_get_game_mode() == 3 || race_get_game_mode() == 7) {
        D_800E154C[0] = p[0];
        D_800E1554 = p[0] + n[0];
    } else if ((u8)sys_is_attract_demo()) {
        sys_copy_memory(p[0], p[1], n[1]);
        D_800E154C[0] = p[0];
        D_800E1554 = p[0] + n[1];
    } else if ((u8)race_is_super_special_stage()) {
        if (race_get_game_mode() == 4) {
            t = race_get_knockout_computer_level() - 1;
        } else {
            t = race_get_difficulty();
        }
        if (t >= 0) {
            j = t * 2;
            sys_copy_memory(p[0], p[t * 2], n[t * 2]);
            j++;
            D_800E154C[0] = p[0];
            D_800E1554 = p[0] + n[t * 2];
            sys_copy_memory(D_800E1554, p[j], n[j]);
            D_800E154C[1] = D_800E1554;
            D_800E1554 += n[j];
        }
    }
}
