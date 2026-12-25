/* race_get_player_competitor_number - Turns a player number into that player's place in the list of 16 rally competitors, used to file times and look up standings. */
typedef signed char s8; typedef int s32;
extern s8 D_800E26EC[];

s8 race_get_player_competitor_number(s32 arg0) {
    s8 *p = &D_800E26EC[arg0];
    return p[4];
}
