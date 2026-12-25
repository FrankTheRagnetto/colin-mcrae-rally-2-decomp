/* menu_change_setup_item - Changes one item of the car set-up (tyres, gears, springs, power split, brakes, steering) and charges its time only the first time that item is changed. */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct { s8 f[7]; } Ent;
typedef struct { u8 f[7]; } Flg;
extern Ent D_80078C94[];
extern Flg D_80078CB4[];
extern s32 D_80075D0C[];
s32 menu_get_service_time_left(s32);
void menu_set_service_time_left(s32, s32);

void menu_change_setup_item(s32 arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 0:
        D_80078C94[arg0].f[0] = arg2;
        break;
    case 1:
        D_80078C94[arg0].f[1] = arg2;
        break;
    case 6:
        D_80078C94[arg0].f[6] = arg2 * 10;
        break;
    case 2:
        D_80078C94[arg0].f[2] = arg2 * 10;
        break;
    case 3:
        D_80078C94[arg0].f[3] = arg2 * 10;
        break;
    case 4:
        D_80078C94[arg0].f[4] = arg2 * 10;
        break;
    case 5:
        D_80078C94[arg0].f[5] = arg2 * 10;
        break;
    }
    if (D_80078CB4[arg0].f[arg1] == 0) {
        menu_set_service_time_left(arg0, menu_get_service_time_left(arg0) - D_80075D0C[arg1]);
        D_80078CB4[arg0].f[arg1] = 1;
    }
}
