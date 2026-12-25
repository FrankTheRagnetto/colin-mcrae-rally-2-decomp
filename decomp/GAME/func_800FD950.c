/* ai_get_rival_slowdown_count - Gives how many times in all the head-to-head rival is to be held back for one tick. */
typedef int s32;
typedef struct { s32 a, b; } Pair;
extern Pair D_800FD9C0[][2];
s32 race_get_first_lane_car(void);
s32 race_get_head_to_head_index(void);

s32 ai_get_rival_slowdown_count(void) {
    return D_800FD9C0[race_get_head_to_head_index()][1 - race_get_first_lane_car()].b;
}
