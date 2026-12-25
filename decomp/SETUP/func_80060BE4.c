/* menu_undo_repair - Cancels a repair chosen in the service area: brings back the damage the part arrived with, gives the time back and removes the repaired mark. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 r[20][13]; u8 b[36], x[4], y[3]; } Cfg;
extern Cfg D_80078784[];
extern u8 D_80078C44[][12];
extern s32 D_80075CE0[];
Cfg *car_get_carried_state(s32);
void car_rebuild_damage_for_setup(s32);
void car_load_bent_suspension(s32);
void car_load_bent_wheels(s32);
s32 menu_get_service_time_left(s32);
void menu_set_service_time_left(s32, s32);

void menu_undo_repair(s32 i, s32 k) {
    Cfg *c, *s;
    s32 j;

    c = &D_80078784[i];
    s = car_get_carried_state(i);
    switch (k) {
    case 1:
        c->b[16] = s->b[16];
        menu_set_service_time_left(i, menu_get_service_time_left(i) + D_80075CE0[0]);
        D_80078C44[i][1] = 0;
        break;
    case 2:
        c->b[17] = s->b[17];
        menu_set_service_time_left(i, menu_get_service_time_left(i) + D_80075CE0[1]);
        D_80078C44[i][2] = 0;
        break;
    case 3:
        c->b[8] = s->b[8];
        c->b[9] = s->b[9];
        c->b[10] = s->b[10];
        c->b[11] = s->b[11];
        menu_set_service_time_left(i, menu_get_service_time_left(i) + D_80075CE0[2]);
        car_load_bent_suspension(i);
        D_80078C44[i][3] = 0;
        break;
    case 4:
        c->b[18] = s->b[18];
        menu_set_service_time_left(i, menu_get_service_time_left(i) + D_80075CE0[3]);
        D_80078C44[i][4] = 0;
        break;
    case 5:
        c->b[12] = s->b[12];
        c->b[13] = s->b[13];
        c->b[14] = s->b[14];
        c->b[15] = s->b[15];
        menu_set_service_time_left(i, menu_get_service_time_left(i) + D_80075CE0[4]);
        D_80078C44[i][5] = 0;
        break;
    case 6:
        c->b[19] = s->b[19];
        c->b[20] = s->b[20];
        c->b[21] = s->b[21];
        c->b[22] = s->b[22];
        c->b[23] = s->b[23];
        c->b[24] = s->b[24];
        c->b[28] = s->b[28];
        c->b[29] = s->b[29];
        c->b[30] = s->b[30];
        c->b[31] = s->b[31];
        c->b[32] = s->b[32];
        c->b[33] = s->b[33];
        c->b[34] = s->b[34];
        c->b[35] = s->b[35];
        for (j = 0; j < 3; j++) c->y[j] = s->y[j];
        for (j = 0; j < 4; j++) c->x[j] = s->x[j];
        c->b[0] = s->b[0];
        c->b[1] = s->b[1];
        for (j = 0; j < 20; j++) {
            c->r[j][0] = s->r[j][0];
            c->r[j][1] = s->r[j][1];
            c->r[j][2] = s->r[j][2];
            c->r[j][3] = s->r[j][3];
            c->r[j][4] = s->r[j][4];
            c->r[j][5] = s->r[j][5];
            c->r[j][6] = s->r[j][6];
            c->r[j][7] = s->r[j][7];
            c->r[j][8] = s->r[j][8];
            c->r[j][9] = s->r[j][9];
            c->r[j][10] = s->r[j][10];
            c->r[j][11] = s->r[j][11];
            c->r[j][12] = s->r[j][12];
        }
        menu_set_service_time_left(i, menu_get_service_time_left(i) + D_80075CE0[5]);
        D_80078C44[i][6] = 0;
        car_rebuild_damage_for_setup(i);
        break;
    case 7:
        c->b[6] = s->b[6];
        c->b[7] = s->b[7];
        menu_set_service_time_left(i, menu_get_service_time_left(i) + D_80075CE0[6]);
        D_80078C44[i][7] = 0;
        break;
    case 8:
        c->b[25] = s->b[25];
        menu_set_service_time_left(i, menu_get_service_time_left(i) + D_80075CE0[7]);
        D_80078C44[i][8] = 0;
        break;
    case 9:
        c->b[26] = s->b[26];
        menu_set_service_time_left(i, menu_get_service_time_left(i) + D_80075CE0[8]);
        D_80078C44[i][9] = 0;
        break;
    case 10:
        c->b[27] = s->b[27];
        menu_set_service_time_left(i, menu_get_service_time_left(i) + D_80075CE0[9]);
        D_80078C44[i][10] = 0;
        break;
    case 11:
        c->b[2] = s->b[2];
        c->b[3] = s->b[3];
        c->b[4] = s->b[4];
        c->b[5] = s->b[5];
        menu_set_service_time_left(i, menu_get_service_time_left(i) + D_80075CE0[10]);
        car_load_bent_wheels(i);
        D_80078C44[i][11] = 0;
        break;
    }
}
