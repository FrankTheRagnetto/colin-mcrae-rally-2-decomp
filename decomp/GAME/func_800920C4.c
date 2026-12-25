/* gfx_prepare_paint_flakes - Before a race, makes ten random little triangles to use as flakes of paint, and notes each car's paint colours for them. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 r, g, b, cd; } Col;
typedef struct { s32 unk0; Col c4; Col c8; Col cC; } Prim;
extern Prim D_800DB3E8;
extern u8 *D_800DB400[];
extern Vec D_800DB418[10][3];
extern void *D_800DE5D0[];
void math_scale_vector(Vec *, Vec *, s32);
s32 rand(void);
u8 *car_get_data_section(void *, s32);
s16 car_get_count(void);
s16 *car_get_active_list(void);
#define RND() ((rand() & 0x7FFF) * 2)

#define p2 (&D_800DB418[i][2])
void gfx_prepare_paint_flakes(void) {
    Vec a, b;
    Col c;
    s32 i, j;
    s16 *list;

    c.r = 0xFE;
    c.g = 0xFE;
    c.b = 0xFE;
    c.cd = 1;
    D_800DB3E8.c4 = c;
    D_800DB3E8.c8 = c;
    D_800DB3E8.cC = c;
    for (i = 0; i < 10; i++) {
        Vec *p0 = &D_800DB418[i][0];
        Vec *p1 = &D_800DB418[i][1];
        for (j = 0; j < 3; j++) {
            D_800DB418[i][j].x = RND();
            D_800DB418[i][j].y = RND();
            D_800DB418[i][j].z = RND();
        }
        a.x = p1->x - p0->x;
        a.y = p1->y - p0->y;
        a.z = p1->z - p0->z;
        math_scale_vector(&a, &a, 0x8000);
        a.x = p0->x + a.x;
        a.y = p0->y + a.y;
        a.z = p0->z + a.z;
        b.x = p2->x - a.x;
        b.y = p2->y - a.y;
        b.z = p2->z - a.z;
        math_scale_vector(&b, &b, 0x8000);
        b.x = a.x + b.x;
        b.y = a.y + b.y;
        b.z = a.z + b.z;
        for (j = 0; j < 3; j++) {
            D_800DB418[i][j].x -= b.x;
            D_800DB418[i][j].y -= b.y;
            D_800DB418[i][j].z -= b.z;
            math_scale_vector(&D_800DB418[i][j], &D_800DB418[i][j], 0x3333);
        }
    }
    i = car_get_count();
    list = car_get_active_list();
    while (--i >= 0) {
        s32 k = list[i];
        D_800DB400[k] = car_get_data_section(D_800DE5D0[k], 2);
    }
}
