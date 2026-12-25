/* menu_compute_part_pointers - Works out where on the screen four points of each car part fall, so that pointer lines can link the part to its description. */
typedef int s32; typedef unsigned char u8;
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 a, b; } P2;
extern P2 D_80075DE0[];
extern V3 D_80075E40[][12][4];
extern P2 D_8007BF9C[][4];
void math_turn_point_with_car(s32, V3 *, u8 *, P2 *);
void gfx_project_setup_point(P2 *, u8 *);

void menu_compute_part_pointers(s32 arg0) {
    u8 tmp[16];
    s32 i;
    s32 j;

    for (i = 0; i < 12; i++) {
        for (j = 0; j < 4; j++) {
            math_turn_point_with_car(0, &D_80075E40[arg0][i][j], tmp, &D_80075DE0[i]);
            gfx_project_setup_point(&D_8007BF9C[i][j], tmp);
        }
    }
}
