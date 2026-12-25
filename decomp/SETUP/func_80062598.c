/* menu_set_part_pointer_targets - Starts the four pointers moving towards new places on the car when another part is chosen in the menu. */
typedef int s32;
typedef struct { s32 x, y; } P;
extern P D_80078CD8[][4];
extern P D_80078D60[][4];
extern P D_80078DE0[][4];
extern P D_80078E60[][4];

void menu_set_part_pointer_targets(s32 arg0, P *arg1) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_80078DE0[arg0][i] = D_80078D60[arg0][i];
        D_80078E60[arg0][i] = arg1[i];
        D_80078CD8[arg0][i].x = D_80078E60[arg0][i].x - D_80078DE0[arg0][i].x;
        D_80078CD8[arg0][i].y = D_80078E60[arg0][i].y - D_80078DE0[arg0][i].y;
    }
}
