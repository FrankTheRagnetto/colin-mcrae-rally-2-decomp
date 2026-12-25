/* ai_swap_ghost_recording - Turns the lap just driven into the new ghost, by swapping the player's recording with the ghost's. */
typedef int s32; typedef signed char s8;
typedef struct { s32 v; s32 unk4; s8 b8; s8 b9; } S;
extern S D_800DE3A0;

void ai_swap_ghost_recording(s32 *arg0, s32 arg1, s8 arg2) {
    s32 t;

    if (D_800DE3A0.b9 == arg1) {
        t = D_800DE3A0.v;
        D_800DE3A0.v = *arg0;
        *arg0 = t;
        D_800DE3A0.b8 = arg2;
        D_800DE3A0.b9 = -1;
    }
}
