/* race_sort_turn_times - Puts the times of the players who drove one after the other in order, fastest first, for the final table of a time trial. */
typedef unsigned char u8; typedef int s32;
extern s32 D_800D71AC[];
extern u8 D_800D71BC[];
u8 race_get_current_turn(void);

void race_sort_turn_times(void) {
    s32 best = 0;
    s32 i, j, min, t;

    for (i = 0; i < race_get_current_turn() + 1; i++) {
        min = 0xFFFF;
        for (j = i; j < race_get_current_turn() + 1; j++) {
            if (D_800D71AC[j] != 0 && D_800D71AC[j] < min) {
                min = D_800D71AC[j];
                best = j;
            }
        }
        t = D_800D71AC[i];
        D_800D71AC[i] = D_800D71AC[best];
        D_800D71AC[best] = t;
        t = D_800D71BC[i];
        D_800D71BC[i] = D_800D71BC[best];
        D_800D71BC[best] = t;
    }
}
