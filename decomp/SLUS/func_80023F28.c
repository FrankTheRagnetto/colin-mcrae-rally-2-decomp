/* race_store_arcade_grid_order - Before each arcade championship race, notes every driver's place in the table so far, which then decides where the car lines up. */
typedef int s32; typedef signed char s8;
typedef struct { s8 pad[0x44]; s8 order[12]; s8 rank[12]; } S;
extern S D_80050720;

void race_store_arcade_grid_order(void) {
    s32 i;

    for (i = 0; i < 6; i++) {
        D_80050720.rank[D_80050720.order[i]] = i;
    }
}
