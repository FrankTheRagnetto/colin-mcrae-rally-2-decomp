/* trk_get_column_and_row - Turns a position on the stage into the column and row of the map square under it, without checking that it is inside the map. */
typedef int s32;
typedef struct { s32 x, y, z; } V3;
extern V3 D_800583C0;
extern s32 D_800584D8;

void trk_get_column_and_row(V3 *arg0, s32 *arg1) {
    V3 *p = &D_800583C0;
    s32 x = p->x;
    s32 d = D_800584D8;

    arg1[0] = (arg0->x - (x - d)) / 64 >> 16;
    arg1[1] = (p->y + d - arg0->z) / 64 >> 16;
}
