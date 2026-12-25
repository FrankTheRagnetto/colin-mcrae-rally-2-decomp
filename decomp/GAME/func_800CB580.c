/* race_load_rival_time_table - Picks the rival drivers' time table for the chosen difficulty out of the three that come with the stage, and keeps only that one in memory. */
typedef unsigned char u8; typedef int s32;
extern s32 D_800E2B6C;
extern u8 D_800E2B98;
extern s32 D_800E2B9C;
void sys_copy_memory(s32, s32, s32);
s32 race_get_game_mode(void);
u8 race_get_difficulty(void);
u8 race_get_knockout_computer_level(void);
s32 race_is_against_stage_times(void);
s32 cd_get_pack_item_size(void);
s32 cd_take_next_pack_item(void);
s32 replay_get_stage_data_end(void);

void race_load_rival_time_table(void) {
    s32 src[3];
    s32 len[3];
    s32 dst;
    u8 k;

    D_800E2B98 = 0;
    D_800E2B9C = replay_get_stage_data_end();
    src[0] = cd_take_next_pack_item();
    len[0] = cd_get_pack_item_size();
    src[1] = cd_take_next_pack_item();
    len[1] = cd_get_pack_item_size();
    src[2] = cd_take_next_pack_item();
    len[2] = cd_get_pack_item_size();
    if ((u8)race_is_against_stage_times()) {
        dst = D_800E2B9C;
        if (dst == 0) dst = src[0];
        if ((u8)race_get_game_mode() == 4) {
            k = race_get_knockout_computer_level();
            if (k != 0) k--;
        } else {
            k = race_get_difficulty();
        }
        sys_copy_memory(dst, src[k], len[k]);
        D_800E2B6C = dst;
        D_800E2B9C = dst + len[k];
        if (dst != 0) D_800E2B98 = 1;
    }
}
