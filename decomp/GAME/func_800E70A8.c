/* ai_wants_to_shoot - Tells whether a rival has decided to fire at the player this tick, when the shooting cheat is on. */
typedef signed char s8; typedef int s32;
extern s8 D_800E71F0[];

s8 ai_wants_to_shoot(s32 arg0) {
    s8 *p = &D_800E71F0[arg0];
    return p[0x1B4];
}
