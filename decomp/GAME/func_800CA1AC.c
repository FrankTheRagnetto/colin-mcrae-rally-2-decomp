/* race_get_start_position - Gives the place on the ground where a car starts: its own grid slot when there are rivals, otherwise the stage's start or the second lane of a head-to-head. */
typedef int s32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { s32 cur; s32 unk4; Vec pos[1]; } State;
extern State D_800E2580;
s32 race_has_rival_cars(void);
s32 race_is_head_to_head_stage(void);

void race_get_start_position(s32 arg0, Vec *arg1, Vec *arg2) {
    if (race_has_rival_cars() & 0xFF) {
        arg2->x = D_800E2580.pos[arg0].x;
        arg2->z = D_800E2580.pos[arg0].z;
    } else if ((race_is_head_to_head_stage() & 0xFF) && arg0 != D_800E2580.cur) {
        arg2->x = arg1[1].x;
        arg2->z = arg1[1].z;
    } else {
        arg2->x = arg1[0].x;
        arg2->z = arg1[0].z;
    }
}
