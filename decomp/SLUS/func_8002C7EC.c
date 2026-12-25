/* gfx_set_near_sorting_distance - Sets the distance, a little short of the player's car, below which roadside objects are layered over each other by a different rule. (a best reading, not sure) */
typedef int s32;
extern s32 D_80049D4C;

void gfx_set_near_sorting_distance(s32 arg0) {
    D_80049D4C = arg0 / 2048;
}
