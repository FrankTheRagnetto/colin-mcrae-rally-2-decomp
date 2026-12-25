/* replay_play_all - Every tick, moves all the recordings being played one step forward, except in the self-running demo of an arcade race. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
u8 sys_is_attract_demo(void);
u8 race_get_game_mode(void);
extern s32 *D_800E1524[];

void replay_play_all(void) {
    s32 i;
    for (i = 0; i < 0xA; i++) {
        if (!sys_is_attract_demo() || race_get_game_mode() != 6) {
            replay_play_step(*D_800E1524[i]);
        }
    }
}
