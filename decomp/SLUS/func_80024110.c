/* race_take_back_rally_points - Takes away the championship points given for the last rally, when the player restarts that rally from its last stage. */
typedef signed char s8; typedef int s32;
typedef struct { s32 x0[8]; s32 pos[16]; s8 vel[16]; } S;
extern S D_80050640;

void race_take_back_rally_points(void) {
    s32 i;
    for (i = 0; i < 16; i++) {
        D_80050640.pos[i] -= D_80050640.vel[i] << 16;
    }
}
