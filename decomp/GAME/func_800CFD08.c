/* gfx_clear_skid_marks - Wipes out all the tyre marks and forgets where the wheels last touched the ground, for a fresh start. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { s32 f0; s32 p4[6]; } Sample;
extern Vec D_800DEC38[][4];
extern u8 D_800DECA0[][4];
extern u8 D_800DED08[][4];
extern s32 D_800DED0C[][4];
extern u8 D_800DED1C[][4];
extern u8 D_800DED20[][4];
extern s32 D_800E2D38[][4];
extern Sample D_800E2D58[][4][28];
extern u8 D_800E3998[][4][28];
extern u8 D_800E3A38[][4];

void gfx_clear_skid_marks(void) {
    s32 i, j, k;

    for (i = 0; i < 1; i++) {
        for (j = 0; j < 28; j++) {
            for (k = 0; k < 4; k++) {
                D_800E3998[i][k][j] = 0;
                D_800E2D58[i][k][j].f0 = 0;
            }
        }
    }
    for (j = 0; j < 1; j++) {
        for (k = 0; k < 4; k++) {
            D_800E2D38[j][k] = 0;
            D_800DED08[j][k] = 0;
            D_800DED0C[j][k] = 0;
            D_800DED1C[j][k] = 0;
            D_800E3A38[j][k] = 0;
            D_800DED20[j][k] = 0;
            D_800DEC38[j][k].x = 0;
            D_800DEC38[j][k].y = 0;
            D_800DEC38[j][k].z = 0;
            D_800DECA0[j][k] = 1;
        }
    }
}
