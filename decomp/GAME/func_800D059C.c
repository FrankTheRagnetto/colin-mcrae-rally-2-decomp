/* gfx_advance_skid_marks - Moves on to the next piece of tyre mark for each wheel of the first car; each wheel keeps its last 28 pieces. */
typedef int s32; typedef unsigned char u8;
extern s32 D_800E2D38[][4];
extern u8 D_800E2D48[][4];

void gfx_advance_skid_marks(s32 arg0) {
    s32 i;

    if (arg0 <= 0) {
        for (i = 0; i < 4; i++) {
            if (D_800E2D48[arg0][i]) {
                D_800E2D38[arg0][i] = (D_800E2D38[arg0][i] + 1) % 28;
                D_800E2D48[arg0][i] = 0;
            }
        }
    }
}
