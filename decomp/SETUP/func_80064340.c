/* car_build_outline_for_setup - Works out the simple outline of the car shown in the set-up screens (box corners, bonnet and boot height, roof) from the sizes of its model, and notes where its wheels are, each turned at random. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { u8 pad0[0x18]; u8 m[4]; } Part;
typedef struct { s32 x0, x4, x8; Part *part[4]; } Model;
typedef struct { Model *model; V p[20]; V c[4]; s32 x124; s32 ang[4]; } Body;
typedef struct { u8 pad0[0x21C]; s32 x0, x1, z0, z1; } Car;
extern Model D_80078F30[];
extern Body D_80079244[];
s32 math_mul_fixed(s32, s32);
void math_scale_vector(V *, V *, s32);
u32 car_get_base_model(u8);
u8 race_get_player_car(u8);
void math_get_matrix_position(V *, u8 *);
s32 rand(void);

void car_build_outline_for_setup(Car *arg0, s32 arg1) {
    V size, t;
    s32 w, back, l, h1, h2, i;
    Body *b;

    b = &D_80079244[arg1];
    b->model = &D_80078F30[arg1];
    b->x124 = 0;
    for (i = 0; i < 4; i++) {
        math_get_matrix_position(&b->c[i], b->model->part[i]->m);
        b->ang[i] = math_mul_fixed((rand() & 0x7FFF) * 2, 0x1680000);
    }
    switch (car_get_base_model(race_get_player_car(arg1))) {
    case 3:
        size.x = 0x44560;
        size.y = 0x15EB8;
        size.z = 0x1CFDF;
        w = 0x1CCCC;
        back = 0x14CCC;
        l = 0x4CCC;
        h1 = 0xB0A3;
        h2 = 0xFA9F;
        break;
    case 0:
        size.x = 0x426E9;
        size.y = 0x16B85;
        size.z = 0x1C51E;
        w = 0x1CCCC;
        back = 0x8000;
        l = 0x3D70;
        h1 = 0xCF5C;
        h2 = 0x10CCC;
        break;
    case 6:
        size.x = 0x3E3D7;
        size.y = 0x15EB8;
        size.z = 0x1C28F;
        w = 0x1AE14;
        back = 0x9C28;
        l = 0x4CCC;
        h1 = 0xCF5C;
        h2 = 0xFAE1;
        break;
    case 2:
        size.x = 0x40F5C;
        size.y = 0x163D7;
        size.z = 0x1C51E;
        w = 0x1CCCC;
        back = 0x451E;
        l = 0x4CCC;
        h1 = 0xCF5C;
        h2 = 0x1147A;
        break;
    case 7:
        size.x = 0x475C2;
        size.y = 0x1570A;
        size.z = 0x1C28F;
        w = 0x1E147;
        back = 0x1028F;
        l = 0x4CCC;
        h1 = 0xCF5C;
        h2 = 0xFAE1;
        break;
    case 1:
        size.x = 0x4451E;
        size.y = 0x15999;
        size.z = 0x1D70A;
        w = 0x1CCCC;
        back = 0xF851;
        l = 0x570A;
        h1 = 0xCF5C;
        h2 = 0x1147A;
        break;
    case 8:
        size.x = 0x30083;
        size.y = 0x14041;
        size.z = 0x18000;
        w = 0x13333;
        back = 0x4CCC;
        l = 0x2666;
        h1 = 0xB5C2;
        h2 = 0xFA9F;
        break;
    case 5:
        size.x = 0x41C28;
        size.y = 0x154BC;
        size.z = 0x1D47A;
        w = 0x1C000;
        back = 0x10000;
        l = 0x4CCC;
        h1 = 0xE3D7;
        h2 = 0x12DD2;
        break;
    case 4:
        size.x = 0x40312;
        size.y = 0x14CCC;
        size.z = 0x1C51E;
        w = 0x1C000;
        back = 0xCCCC;
        l = 0x4CCC;
        h1 = 0xE3D7;
        h2 = 0x12DD2;
        break;
    case 9:
        size.x = 0x3B958;
        size.y = 0x15DB2;
        size.z = 0x1E041;
        w = 0x1A666;
        back = 0x9999;
        l = 0x4CCC;
        h1 = 0xE3D7;
        h2 = 0xE106;
        break;
    case 11:
        size.x = 0x3D333;
        size.y = 0x15999;
        size.z = 0x1C312;
        w = 0x1A666;
        back = 0x9999;
        l = 0x4CCC;
        h1 = 0xE3D7;
        h2 = 0xE106;
        break;
    case 10:
        size.x = 0x3B333;
        size.y = 0x106A7;
        size.z = 0x1CF5C;
        w = 0x1A666;
        back = 0x13333;
        l = 0x4CCC;
        h1 = 0xCA3D;
        h2 = 0xE106;
        break;
    case 12:
        size.x = 0x3EC49;
        size.y = 0x146A7;
        size.z = 0x1C28F;
        w = 0x1A666;
        back = 0x13333;
        l = 0x4CCC;
        h1 = 0xCA3D;
        h2 = 0xE106;
        break;
    }
    math_scale_vector(&t, &size, 0x8000);
    b->p[1].x = t.x;
    b->p[1].y = -t.y;
    b->p[1].z = -t.z;
    b->p[0].x = t.x;
    b->p[0].y = -t.y;
    b->p[0].z = t.z;
    b->p[2].x = -t.x;
    b->p[2].y = -t.y;
    b->p[2].z = t.z;
    b->p[3].x = -t.x;
    b->p[3].y = -t.y;
    b->p[3].z = -t.z;
    b->p[5].x = t.x;
    b->p[5].y = t.y;
    b->p[5].z = -t.z;
    b->p[4].x = t.x;
    b->p[4].y = t.y;
    b->p[4].z = t.z;
    b->p[6].x = -t.x;
    b->p[6].y = t.y;
    b->p[6].z = t.z;
    b->p[7].x = -t.x;
    b->p[7].y = t.y;
    b->p[7].z = -t.z;
    b->p[8].x = arg0->x0;
    b->p[8].y = -t.y;
    b->p[8].z = arg0->z0;
    b->p[9].x = arg0->x0;
    b->p[9].y = -t.y;
    b->p[9].z = arg0->z1;
    b->p[10].x = arg0->x1;
    b->p[10].y = -t.y;
    b->p[10].z = arg0->z0;
    b->p[11].x = arg0->x1;
    b->p[11].y = -t.y;
    b->p[11].z = arg0->z1;
    b->p[12].x = arg0->x0;
    b->p[12].y = h1 - t.y;
    b->p[12].z = arg0->z0;
    b->p[13].x = arg0->x0;
    b->p[13].y = h1 - t.y;
    b->p[13].z = arg0->z1;
    b->p[14].x = arg0->x1;
    b->p[14].y = h2 - t.y;
    b->p[14].z = arg0->z0;
    b->p[15].x = arg0->x1;
    b->p[15].y = h2 - t.y;
    b->p[15].z = arg0->z1;
    b->p[16].x = t.x - w;
    b->p[16].y = t.y;
    b->p[16].z = l - t.z;
    b->p[17].x = t.x - w;
    b->p[17].y = t.y;
    b->p[17].z = t.z - l;
    b->p[18].x = back - t.x;
    b->p[18].y = t.y;
    b->p[18].z = t.z - l;
    b->p[19].x = back - t.x;
    b->p[19].y = t.y;
    b->p[19].z = l - t.z;
}
