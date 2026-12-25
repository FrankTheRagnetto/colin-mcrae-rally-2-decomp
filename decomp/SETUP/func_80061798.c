/* menu_undo_setup_item - Puts one item of the car set-up back to how it was on arrival and gives the time back to the player. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 f[7]; } R;
extern s32 D_80075D0C[];
extern R D_80078C74[];
extern R D_80078C94[];
extern u8 D_80078CB4[];
s32 menu_get_service_time_left(s32);
void menu_set_service_time_left(s32, s32);

void menu_undo_setup_item(s32 arg0, s32 arg1) {
    switch (arg1) {
    case 0:
        D_80078C94[arg0].f[0] = D_80078C74[arg0].f[0];
        break;
    case 1:
        D_80078C94[arg0].f[1] = D_80078C74[arg0].f[1];
        break;
    case 6:
        D_80078C94[arg0].f[6] = D_80078C74[arg0].f[6];
        break;
    case 2:
        D_80078C94[arg0].f[2] = D_80078C74[arg0].f[2];
        break;
    case 3:
        D_80078C94[arg0].f[3] = D_80078C74[arg0].f[3];
        break;
    case 4:
        D_80078C94[arg0].f[4] = D_80078C74[arg0].f[4];
        break;
    case 5:
        D_80078C94[arg0].f[5] = D_80078C74[arg0].f[5];
        break;
    }
    menu_set_service_time_left(arg0, menu_get_service_time_left(arg0) + D_80075D0C[arg1]);
    D_80078CB4[arg1 + arg0 * 7] = 0;
}
