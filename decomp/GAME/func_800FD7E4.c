/* race_get_head_to_head_driver - Gives the first or second driver of the pair racing in a given turn of a two-car stage. */
typedef signed char s8; typedef int s32;
extern s8 race_hold_head_to_head_pairs[][2]; /* data: the split calls it func_ */

s8 race_get_head_to_head_driver(s32 arg0, s32 arg1) {
    return race_hold_head_to_head_pairs[arg0][arg1];
}
