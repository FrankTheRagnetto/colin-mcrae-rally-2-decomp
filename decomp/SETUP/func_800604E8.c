/* menu_repair_part - In the service area, repairs one chosen part of the car: sets its damage to zero, takes the repair time from the player's time left and marks the part as repaired. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { u8 f[12]; s8 id; } Part;
typedef struct {
    Part part[20];
    u8 f104, f105;
    u8 f106[4], f10A[2], f10C[4], f110[4];
    u8 f114, f115, f116;
    u8 f117[6];
    u8 f11D, f11E, f11F;
    u8 f120[8];
    u8 f128[4], f12C[3];
} Car;
extern Car D_80078784[];
extern u8 D_80078C44[][12];
extern s32 D_80075CE0;
extern s32 D_80075CE4;
extern s32 D_80075CE8;
extern s32 D_80075CEC;
extern s32 D_80075CF0;
extern s32 D_80075CF4;
extern s32 D_80075CF8;
extern s32 D_80075CFC;
extern s32 D_80075D00;
extern s32 D_80075D04;
extern s32 D_80075D08;
void car_restore_clean_body(s32);
void car_straighten_suspension(s32);
void car_straighten_wheels(s32);
s32 menu_get_service_time_left(s32);
void menu_set_service_time_left(s32, s32);

void menu_repair_part(s32 arg0, s32 arg1) {
    Car *p = &D_80078784[arg0];
    s32 i;
    u8 a, b, c;

    switch (arg1) {
    case 1:
        if (p->f114) {
            p->f114 = 0;
            menu_set_service_time_left(arg0, menu_get_service_time_left(arg0) - D_80075CE0);
            D_80078C44[arg0][1] = 1;
        }
        break;
    case 2:
        if (p->f115) {
            p->f115 = 0;
            menu_set_service_time_left(arg0, menu_get_service_time_left(arg0) - D_80075CE4);
            D_80078C44[arg0][2] = 1;
        }
        break;
    case 3:
        if (p->f10C[0] || p->f10C[1] || p->f10C[2] || p->f10C[3]) {
            p->f10C[0] = 0;
            p->f10C[1] = 0;
            p->f10C[2] = 0;
            p->f10C[3] = 0;
            menu_set_service_time_left(arg0, menu_get_service_time_left(arg0) - D_80075CE8);
            car_straighten_suspension(arg0);
            D_80078C44[arg0][3] = 1;
        }
        break;
    case 4:
        if (p->f116) {
            p->f116 = 0;
            menu_set_service_time_left(arg0, menu_get_service_time_left(arg0) - D_80075CEC);
            D_80078C44[arg0][4] = 1;
        }
        break;
    case 5:
        if (p->f110[0] || p->f110[1] || p->f110[2] || p->f110[3]) {
            p->f110[0] = 0;
            p->f110[1] = 0;
            p->f110[2] = 0;
            p->f110[3] = 0;
            menu_set_service_time_left(arg0, menu_get_service_time_left(arg0) - D_80075CF0);
            D_80078C44[arg0][5] = 1;
        }
        break;
    case 6:
        c = b = a = 0;
        if (p->f117[0] || p->f117[1] || p->f117[2] || p->f117[3] || p->f117[4] || p->f117[5] || p->f120[0] || p->f120[1] || p->f120[2] || p->f120[3] || p->f120[4] || p->f120[5] || p->f120[6] || p->f120[7]) {
            b = 1;
        }
        for (i = 0; i < 3; i++) {
            if (p->f12C[i]) a = 1;
        }
        for (i = 0; i < 4; i++) {
            if (p->f128[i]) a = 1;
        }
        if (p->f104) c = 1;
        if (b || a || c) {
            p->f117[0] = 0;
            p->f117[1] = 0;
            p->f117[2] = 0;
            p->f117[3] = 0;
            p->f117[4] = 0;
            p->f117[5] = 0;
            p->f120[0] = 0;
            p->f120[1] = 0;
            p->f120[2] = 0;
            p->f120[3] = 0;
            p->f120[4] = 0;
            p->f120[5] = 0;
            p->f120[6] = 0;
            p->f120[7] = 0;
            for (i = 0; i < 3; i++) {
                p->f12C[i] = 0;
            }
            for (i = 0; i < 4; i++) {
                p->f128[i] = 0;
            }
            p->f104 = 0;
            p->f105 = 0;
            for (i = 0; i < 20; i++) {
                p->part[i].f[0] = 0;
                p->part[i].f[1] = 0;
                p->part[i].f[2] = 0;
                p->part[i].f[3] = 0;
                p->part[i].f[4] = 0;
                p->part[i].f[5] = 0;
                p->part[i].f[6] = 0;
                p->part[i].f[7] = 0;
                p->part[i].f[8] = 0;
                p->part[i].f[9] = 0;
                p->part[i].f[10] = 0;
                p->part[i].f[11] = 0;
                p->part[i].id = -1;
            }
            menu_set_service_time_left(arg0, menu_get_service_time_left(arg0) - D_80075CF4);
            D_80078C44[arg0][6] = 1;
        }
        car_restore_clean_body(arg0);
        break;
    case 7:
        if (p->f10A[0] || p->f10A[1]) {
            p->f10A[0] = 0;
            p->f10A[1] = 0;
            menu_set_service_time_left(arg0, menu_get_service_time_left(arg0) - D_80075CF8);
            D_80078C44[arg0][7] = 1;
        }
        break;
    case 8:
        if (p->f11D) {
            p->f11D = 0;
            menu_set_service_time_left(arg0, menu_get_service_time_left(arg0) - D_80075CFC);
            D_80078C44[arg0][8] = 1;
        }
        break;
    case 9:
        if (p->f11E) {
            p->f11E = 0;
            menu_set_service_time_left(arg0, menu_get_service_time_left(arg0) - D_80075D00);
            D_80078C44[arg0][9] = 1;
        }
        break;
    case 10:
        if (p->f11F) {
            p->f11F = 0;
            menu_set_service_time_left(arg0, menu_get_service_time_left(arg0) - D_80075D04);
            D_80078C44[arg0][10] = 1;
        }
        break;
    case 11:
        if (p->f106[0] || p->f106[1] || p->f106[2] || p->f106[3]) {
            p->f106[0] = 0;
            p->f106[1] = 0;
            p->f106[2] = 0;
            p->f106[3] = 0;
            menu_set_service_time_left(arg0, menu_get_service_time_left(arg0) - D_80075D08);
            car_straighten_wheels(arg0);
            D_80078C44[arg0][11] = 1;
        }
        break;
    }
}
