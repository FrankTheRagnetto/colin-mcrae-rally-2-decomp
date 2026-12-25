/* menu_move_part_pointers - Slides the four pointer ends on the car towards the places of the newly chosen part, or puts them straight there when the movement is over. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 x, y; } P;
extern P D_80078CD8[][4];
extern P D_80078D60[][4];
extern P D_80078DE0[][4];
extern P D_80078E60[][4];

void menu_move_part_pointers(s32 arg0, u8 arg1, s32 arg2) {
    s32 i;

    if (!arg1) {
        for (i = 0; i < 4; i++) {
            D_80078D60[arg0][i].x = D_80078DE0[arg0][i].x + D_80078CD8[arg0][i].x * arg2 / 100;
            D_80078D60[arg0][i].y = D_80078DE0[arg0][i].y + D_80078CD8[arg0][i].y * arg2 / 100;
        }
    } else {
        for (i = 0; i < 4; i++) {
            D_80078D60[arg0][i] = D_80078E60[arg0][i];
        }
    }
}
