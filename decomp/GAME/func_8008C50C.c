/* car_init_specs - Prepares a car for the stage: gives it the size, weight, engine power and rev limit of its model, then applies the player's set-up choices, the gearbox type, headlights at night and the cheats. */
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { s32 m[3][3]; } M;
typedef struct { u8 p0[0x18]; V pos; u8 p24[0x24]; M m; } O;
typedef struct {
    M m;
    u8 p24[0xC];
    M m30;
    u8 p54[0x178];
    V dim;
    V half;
    V c[8];
    u8 p244[0x60];
    V pos;
    u8 p2B0[0x6C];
    V ax;
    V ay;
    V az;
    u8 p340[0x3C];
    V wp[4];
    u8 p3AC[0xC];
    s32 f3B8;
    s32 f3BC;
    s32 f3C0;
    u8 p3C4[0x318];
    O *b;
    O *w[4];
    M *m1;
    M *m2;
    u8 p6F8[0x14];
    s32 f70C;
    s32 f710;
    s32 f714;
    s32 f718;
    s32 f71C;
    s32 f720;
    s32 f724;
    s32 f728;
    u8 p72C[0xC];
    s32 f738;
    s32 f73C;
    s32 f740;
    s32 f744;
    s32 f748;
    s32 f74C;
    u8 p750[0x18];
    s32 f768;
    s32 f76C;
    s32 f770;
    s32 f774;
    s32 f778;
    s32 f77C;
    s32 f780;
    s32 f784;
    s32 f788;
    s32 f78C;
    s32 f790;
    s32 f794;
    s32 f798;
    s32 f79C;
    s32 f7A0;
    s32 f7A4;
    s32 f7A8;
    s32 f7AC;
    s32 f7B0;
    s32 f7B4;
    s32 f7B8;
    u8 p7BC[0x18];
    s32 f7D4;
    s32 f7D8;
    s32 f7DC;
    s32 f7E0;
    s32 f7E4;
    s32 f7E8;
    u8 p7EC[0x8];
    s32 f7F4;
    s32 f7F8;
    u8 p7FC[0xD4];
    V f8D0;
    u8 p8DC[0x154];
    s32 fA30;
    s32 fA34;
    u8 pA38[0x62];
    s16 fA9A;
    u8 pA9C[0x1A];
    s16 fAB6;
    u8 pAB8[0x2];
    s8 id;
    s8 kind;
    s8 fABC;
    u8 pABD[0x1];
    s8 fABE;
    u8 pABF[0xA];
    s8 fAC9;
    u8 pACA[0x19];
    u8 fAE3;
    u8 pAE4[0x4];
    s32 fAE8;
    u8 fAEC;
    u8 fAED;
    u8 pAEE[0x1];
    u8 fAEF;
    u8 pAF0[0x8];
    u8 fAF8;
    u8 fAF9;
    u8 pAFA[0x5];
    u8 fAFF;
} Car;

extern Car *D_800DB1CC;
extern V D_800DB1D8;
extern s32 D_800DB208;
#define CAR D_800DB1CC
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
s32 math_reciprocal_fixed(s32);
void math_scale_vector(V *, V *, s32);
s32 math_vector_length(V *);
u8 car_has_turbo(s32);
u8 car_has_adjustable_drive_split(s32);
s32 car_get_base_model(s32);
u8 race_get_game_mode(void);
u8 race_is_taking_turns(void);
u8 sys_is_attract_demo(void);
u8 race_is_ghost_enabled(void);
u8 race_is_cheat_on(s32);
s8 ai_get_computer_driver(u8);
u8 race_get_player_car(u8);
u8 race_get_player_gearbox(u8);
u32 *track_get_stage_weather(u8);
u16 track_get_start_time_of_day(void);
u16 trk_get_end_time_of_day(void);
u8 track_get_stage(void);
u8 race_get_view_count(void);
s8 *car_get_player_setup(s32);
u8 race_is_arcade(void);
u8 race_is_super_special_stage(void);
u8 race_has_rival_cars(void);
u8 race_is_time_trial(void);
s8 *car_get_rally_default_setup(void);
void math_get_matrix_position(V *, V *);
void math_get_matrix_x_axis(V *, M *);
void math_get_matrix_y_axis(V *, M *);
void math_get_matrix_z_axis(V *, M *);
u8 race_get_current_turn(void);
s32 car_count_needed(void);
void car_set_suspension(s32);
void car_set_gear_ratios(s32);
void car_attach_models(s32, Car *);
void car_update_body_corners(Car *);
s8 *car_get_arcade_setup(void);
s8 *car_get_rally_setup(void);
s32 ai_get_ghost_player(void);

static inline void vsub(V *a, V *b) {
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}

static inline void vsub3(V *d, V *a, V *b) {
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

void car_init_specs(Car *arg0, O *arg1, s32 arg2, V *arg3, s32 arg4, u8 arg5) {
    V tmp;
    V off;
    s32 mass = 0;
    u8 ghost = 0;
    u8 net = 0;
    u8 heavy;
    s32 dx, dw, dzf, dzr;
    Car *c;
    V *p;
    s32 hx, hy, hz;
    s32 i;
    s32 x;
    s32 v;
    s8 *set;
    u32 *rec;

    CAR = arg0;
    if (race_is_time_trial() && race_is_ghost_enabled() && arg4 == car_count_needed() - 1) {
        if (ai_get_ghost_player() == -1) {
do {
            arg2 = 0;
} while (0);
            ghost = 1;
        } else {
do {
            arg2 = car_get_base_model(race_get_player_car(ai_get_ghost_player()));
} while (0);
            net = 1;
        }
    }
    CAR->id = arg4;
    CAR->kind = arg2;
    if (arg5 == 0) {
        car_attach_models(arg4, arg0);
    }
    CAR->fA30 = math_mul_fixed(0x5999, 0x20000);
    CAR->fA34 = CAR->fA30 + math_mul_fixed(0x5999, 0x18000);
    for (i = 0; i < 4; i++) {
        math_get_matrix_position(&CAR->wp[i], &CAR->w[i]->pos);
        if (race_is_cheat_on(6)) {
            CAR->wp[i].y -= CAR->fA30;
        }
    }
    CAR->pos = *arg3;
    CAR->fABE = 0;
    CAR->m1 = &CAR->m;
    math_get_matrix_x_axis(&CAR->ax, &arg1->m);
    math_get_matrix_y_axis(&CAR->ay, &arg1->m);
    math_get_matrix_z_axis(&CAR->az, &arg1->m);
    CAR->m1->m[0][0] = CAR->ax.x;
    CAR->m1->m[1][0] = CAR->ax.y;
    CAR->m1->m[2][0] = CAR->ax.z;
    CAR->m1->m[0][1] = CAR->ay.x;
    CAR->m1->m[1][1] = CAR->ay.y;
    CAR->m1->m[2][1] = CAR->ay.z;
    CAR->m1->m[0][2] = CAR->az.x;
    CAR->m1->m[1][2] = CAR->az.y;
    CAR->m1->m[2][2] = CAR->az.z;
    CAR->m2 = &CAR->m30;
    math_get_matrix_x_axis(&tmp, &CAR->b->m);
    CAR->m1->m[0][0] = tmp.x;
    CAR->m1->m[1][0] = tmp.y;
    CAR->m1->m[2][0] = tmp.z;
    math_get_matrix_y_axis(&tmp, &CAR->b->m);
    CAR->m1->m[0][1] = tmp.x;
    CAR->m1->m[1][1] = tmp.y;
    CAR->m1->m[2][1] = tmp.z;
    math_get_matrix_z_axis(&tmp, &CAR->b->m);
    CAR->m1->m[0][2] = tmp.x;
    CAR->m1->m[1][2] = tmp.y;
    CAR->m1->m[2][2] = tmp.z;
    dx = 0;
    dw = 0;
    dzf = 0;
    dzr = 0;
    off.x = 0;
    off.y = 0;
    off.z = 0;
    switch (arg2) {
    case 3:
        CAR->dim.x = 0x44560;
        CAR->dim.y = 0x15EB8;
        CAR->dim.z = 0x1CFDF;
        CAR->f73C = 0x570A;
        CAR->f748 = 0x98B02;
        mass = 0x3E80000;
        CAR->f718 = 0x1CCCC;
        CAR->f71C = 0x14CCC;
        CAR->f720 = 0x4CCC;
        CAR->f728 = 0xB0A3;
        CAR->f724 = 0xFA9F;
        break;
    case 0:
        CAR->dim.x = 0x426E9;
        CAR->dim.y = 0x16B85;
        CAR->dim.z = 0x1C51E;
        CAR->f73C = 0x570A;
        CAR->f748 = 0x98B02;
        mass = 0x3E80000;
        CAR->f718 = 0x1CCCC;
        CAR->f71C = 0x8000;
        CAR->f720 = 0x3D70;
        CAR->f728 = 0xCF5C;
        CAR->f724 = 0x10CCC;
        break;
    case 6:
        CAR->dim.x = 0x3E3D7;
        CAR->dim.y = 0x15EB8;
        CAR->dim.z = 0x1C28F;
        CAR->f73C = 0x63D7;
        CAR->f748 = 0x98B02;
        mass = 0x3A60000;
        CAR->f718 = 0x1AE14;
        CAR->f71C = 0x9C28;
        CAR->f720 = 0x4CCC;
        CAR->f728 = 0xCF5C;
        CAR->f724 = 0xFAE1;
        break;
    case 7:
        CAR->dim.x = 0x475C2;
        CAR->dim.y = 0x1570A;
        CAR->dim.z = 0x1C28F;
        CAR->f73C = 0x4A3D;
        CAR->f748 = 0x88B02;
        mass = 0x3C70000;
        CAR->f718 = 0x1E147;
        CAR->f71C = 0x1028F;
        CAR->f720 = 0x4CCC;
        CAR->f728 = 0xCF5C;
        CAR->f724 = 0xFAE1;
        break;
    case 2:
        CAR->dim.x = 0x40F5C;
        CAR->dim.y = 0x163D7;
        CAR->dim.z = 0x1C51E;
        CAR->f73C = 0x5687;
        CAR->f748 = 0x98B02;
        mass = 0x3E80000;
        CAR->f718 = 0x1CCCC;
        CAR->f71C = 0x451E;
        CAR->f720 = 0x4CCC;
        CAR->f728 = 0xCF5C;
        CAR->f724 = 0x1147A;
        break;
    case 1:
        CAR->dim.x = 0x4451E;
        CAR->dim.y = 0x15999;
        CAR->dim.z = 0x1D70A;
        CAR->f73C = 0x570A;
        CAR->f748 = 0x98B02;
        mass = 0x4000000;
        CAR->f718 = 0x1CCCC;
        CAR->f71C = 0xF851;
        CAR->f720 = 0x570A;
        CAR->f728 = 0xCF5C;
        CAR->f724 = 0x1147A;
        break;
    case 8:
        CAR->dim.x = 0x30083;
        CAR->dim.y = 0x14041;
        CAR->dim.z = 0x18000;
        CAR->f73C = 0x3AE1;
        CAR->f748 = 0x88B02;
        mass = 0x1BF0000;
        CAR->f718 = 0x13333;
        CAR->f71C = 0x4CCC;
        CAR->f720 = 0x2666;
        CAR->f728 = 0xB5C2;
        CAR->f724 = 0xFA9F;
        break;
    case 5:
        CAR->dim.x = 0x41C28;
        CAR->dim.y = 0x154BC;
        CAR->dim.z = 0x1D47A;
        CAR->f73C = 0x5C28;
        CAR->f748 = 0x98B02;
        mass = 0x3E80000;
        CAR->f718 = 0x1C000;
        CAR->f71C = 0x10000;
        CAR->f720 = 0x4CCC;
        CAR->f728 = 0xE3D7;
        CAR->f724 = 0x12DD2;
        break;
    case 4:
        CAR->dim.x = 0x40312;
        CAR->dim.y = 0x14CCC;
        CAR->dim.z = 0x1C51E;
        CAR->f73C = 0x570A;
        CAR->f748 = 0x98B02;
        mass = 0x3E80000;
        CAR->f718 = 0x1C000;
        CAR->f71C = 0xCCCC;
        CAR->f720 = 0x4CCC;
        CAR->f728 = 0xE3D7;
        CAR->f724 = 0x12DD2;
        break;
    case 9:
        CAR->dim.x = 0x3B958;
        CAR->dim.y = 0x15DB2;
        CAR->dim.z = 0x1E041;
        CAR->f73C = 0x6666;
        CAR->f748 = 0x98B02;
        mass = 0x3450000;
        CAR->f718 = 0x1A666;
        CAR->f71C = 0x9999;
        CAR->f720 = 0x4CCC;
        CAR->f728 = 0xE3D7;
        CAR->f724 = 0xE106;
        break;
    case 11:
        CAR->dim.x = 0x3D333;
        CAR->dim.y = 0x15999;
        CAR->dim.z = 0x1C312;
        CAR->f73C = 0x75C2;
        CAR->f748 = 0x98B02;
        mass = 0x2FC0000;
        CAR->f718 = 0x1A666;
        CAR->f71C = 0x9999;
        CAR->f720 = 0x4CCC;
        CAR->f728 = 0xE3D7;
        CAR->f724 = 0xE106;
        break;
    case 10:
        CAR->dim.x = 0x3B333;
        CAR->dim.y = 0x106A7;
        CAR->dim.z = 0x1CF5C;
        CAR->f73C = 0x570A;
        CAR->f748 = 0x98B02;
        mass = 0x2DC0000;
        CAR->f718 = 0x1A666;
        CAR->f71C = 0x13333;
        CAR->f720 = 0x4CCC;
        CAR->f728 = 0xCA3D;
        CAR->f724 = 0xE106;
        break;
    case 12:
        CAR->dim.x = 0x3EC49;
        CAR->dim.y = 0x146A7;
        CAR->dim.z = 0x1C28F;
        CAR->f73C = 0x570A;
        CAR->f748 = 0x98B02;
        mass = 0x34E0000;
        CAR->f718 = 0x1A666;
        CAR->f71C = 0x13333;
        CAR->f720 = 0x4CCC;
        CAR->f728 = 0xCA3D;
        CAR->f724 = 0xE106;
        break;
    }

    heavy = 0;
    if (race_has_rival_cars() && race_get_view_count() == 1 && CAR->id != 0) {
        switch (CAR->kind) {
        case 6:
        case 7:
        case 9:
        case 10:
        case 11:
            CAR->f73C = 0x570A;
            CAR->f748 = 0x98B02;
            mass = 0x3E80000;
            heavy = 1;
            break;
        }
    }
    if (race_is_cheat_on(6)) {
        CAR->dim.y += CAR->fA34;
        CAR->f728 += CAR->fA34;
        CAR->f724 += CAR->fA34;
    }
    CAR->f790 = 0;
    CAR->f794 = math_div_fixed(0xC0000, 0x240000);
    CAR->f798 = math_div_fixed(0x100000, 0x220000);
    CAR->f79C = math_div_fixed(0x120000, 0x1D0000);
    CAR->f7A0 = math_div_fixed(0x130000, 0x190000);
    CAR->f7A4 = math_div_fixed(0x110000, 0x130000);
    CAR->f7A8 = math_div_fixed(0x190000, 0x180000);
    CAR->f7AC = -math_div_fixed(0xC0000, 0x240000);
    CAR->f73C -= 0x51E;
    if (race_is_cheat_on(7)) {
        CAR->f73C *= 2;
        CAR->f748 = math_mul_fixed(CAR->f748, 0x14CCC);
    }
    CAR->f710 = mass + 0x780000;
    CAR->f714 = math_reciprocal_fixed(CAR->f710);
    CAR->f7D8 = 0x1333;
    CAR->f7DC = math_reciprocal_fixed(0x30000);
    CAR->fAF8 = car_has_turbo(CAR->kind);
    CAR->fAF9 = car_has_adjustable_drive_split(CAR->kind);
    if (net) {
        set = car_get_player_setup(ai_get_ghost_player());
    } else if (race_is_arcade()) {
        set = car_get_arcade_setup();
    } else if (race_get_game_mode() == 4 || (race_is_super_special_stage() && ai_get_computer_driver(CAR->id) != -1) || (race_is_super_special_stage() && ghost) ||
               (race_is_taking_turns() && arg4 == 1 && race_is_super_special_stage() && !ghost)) {
        set = car_get_rally_setup();
    } else if (ghost) {
        set = car_get_rally_default_setup();
    } else {
        set = car_get_player_setup(CAR->id + race_get_current_turn());
    }
    car_set_suspension(math_mul_fixed(set[2] << 16, 0x28F));
    if (set[4] == 0x32) {
        x = 0x8000;
    } else {
        x = math_mul_fixed(set[4] << 16, 0x28F);
    }
    CAR->f7E4 = x;
    if (CAR->fAF9) {
        if (set[3] == 0x32) {
            x = 0x8000;
        } else {
            x = math_mul_fixed(set[3] << 16, 0x83) + 0x6666;
        }
        if (CAR->kind == 9) {
            x -= 0x2666;
        }
        CAR->f768 = x;
    } else {
        switch (CAR->kind) {
        case 8:
            CAR->f768 = 0x10000;
            break;
        case 7:
            CAR->f768 = 0;
            break;
        case 10:
            CAR->f768 = 0x1999;
            break;
        default:
            CAR->f768 = 0x8000;
            break;
        }
    }
    CAR->f7E0 = math_mul_fixed(0x13333, math_mul_fixed(set[5] << 16, 0x28F)) + 0x3333;
    v = set[0];
    CAR->fAC9 = v;
    car_set_gear_ratios(set[1]);
    x = math_mul_fixed(set[6] << 16, 0x28F);
    CAR->f7B8 = math_mul_fixed(0xCCCC, x) + 0x9999;
    CAR->f7B0 = math_mul_fixed(0xA3D, x) + 0xCCC;
    CAR->f7B4 = math_mul_fixed(0x3333, x) + 0x1999;
    if (heavy) {
        CAR->f768 = 0x8000;
    }
    CAR->f738 = 0x83;
    CAR->f744 = 0xCCC;
    CAR->f74C = math_reciprocal_fixed(CAR->f748);
    CAR->f7F4 = 0x1999;
    CAR->f7E8 = 0xCCC;
    CAR->f7F8 = 0x8000;
    CAR->fABC = 3;
    CAR->fAB6 = 0x2AA;
    CAR->f7D4 = 0x3333;
    CAR->f770 = 0;
    CAR->f774 = math_reciprocal_fixed(CAR->f794);
    CAR->f778 = math_reciprocal_fixed(CAR->f798);
    CAR->f77C = math_reciprocal_fixed(CAR->f79C);
    CAR->f780 = math_reciprocal_fixed(CAR->f7A0);
    CAR->f784 = math_reciprocal_fixed(CAR->f7A4);
    CAR->f788 = math_reciprocal_fixed(CAR->f7A8);
    CAR->f78C = math_reciprocal_fixed(CAR->f7AC);
    CAR->f76C = CAR->f768;
    math_scale_vector(&tmp, &CAR->dim, 0x8000);
    CAR->f70C = math_vector_length(&tmp);
    CAR->f3B8 = 1;
    CAR->f3BC = 2;
    CAR->f3C0 = 1;
    hx = CAR->dim.x / 2;
    hy = CAR->dim.y / 2;
    hz = CAR->dim.z / 2;
    CAR->half.x = hx;
    CAR->half.y = hy;
    CAR->half.z = hz;
#define SET(n, a, b, d) CAR->c[n].x = a hx; CAR->c[n].y = b hy; CAR->c[n].z = d hz;
    SET(1, , -, -)
    SET(0, , -, )
    SET(2, -, -, )
    SET(3, -, -, -)
    SET(5, , , -)
    SET(4, , , )
    SET(6, -, , )
    SET(7, -, , -)
    for (i = 0; i < 8; i++) {
        p = (V *)((u8 *)CAR + i * 12 + 0x1E4);
        p->x -= off.x;
        p->y -= off.y;
        p->z -= off.z;
    }
    CAR->c[1].x -= dx;
    CAR->c[0].x -= dx;
    CAR->c[3].x += dw;
    CAR->c[2].x += dw;
    CAR->c[1].z += dzf;
    CAR->c[3].z += dzf;
    CAR->c[0].z += dzr;
    CAR->c[2].z += dzr;
    car_update_body_corners(CAR);
    D_800DB1D8.x = 0;
    D_800DB1D8.y = -0x8000;
    D_800DB1D8.z = 0;
    CAR->f8D0.x = 0;
    CAR->f8D0.y = 0x10000;
    CAR->f8D0.z = 0;
    if (net) {
        if (race_get_player_gearbox(ai_get_ghost_player()) == 0) {
            CAR->fAE8 = 1;
        } else {
            CAR->fAE8 = 2;
        }
    } else if (ghost) {
        CAR->fAE8 = 2;
    } else if (CAR->id < race_get_view_count()) {
        if (race_get_player_gearbox(CAR->id + race_get_current_turn()) == 0) {
            CAR->fAE8 = 1;
        } else {
            CAR->fAE8 = 2;
        }
    } else {
        CAR->fAE8 = 2;
    }
    rec = track_get_stage_weather(track_get_stage());
    if (track_get_start_time_of_day() <= 500 || trk_get_end_time_of_day() >= 1800 || (rec[0] >= 3 && rec[1] >= 3)) {
        CAR->fAEF = 1;
    } else {
        CAR->fAEF = 0;
    }
    CAR->fAED = 1;
    if (race_get_game_mode() == 5 || race_get_game_mode() == 6 || race_get_game_mode() == 7 || (race_get_game_mode() == 4 && CAR->id != 0) ||
        (race_is_super_special_stage() && ai_get_computer_driver(CAR->id) != -1) || (race_is_time_trial() && race_is_ghost_enabled()) || sys_is_attract_demo()) {
        CAR->fAED = 0;
    }
    if (race_is_taking_turns() && arg4 == 1 && race_is_super_special_stage()) {
        CAR->fAED = 0;
    }
    if (race_get_game_mode() == 4) {
        CAR->fAED = 0;
    }
    CAR->fAEC = 0;
    CAR->fA9A = 0;
    CAR->fAFF = 1;
    CAR->fAE3 = 0xFF;
    CAR->f740 = CAR->f73C;
    D_800DB208 = 0x9999;
}
