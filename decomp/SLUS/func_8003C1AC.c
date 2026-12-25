/* gfx_aim_light - Works out which way a light of the 3D scene shines, either from its place towards a target or from a given direction, and hands it to the 3D chip. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; } V3;
typedef struct { s16 x, y, z; } SV;
typedef struct { u8 a[0x19]; u8 type; u8 b[2]; unsigned n; } Light;
extern s32 D_8004B2F0[9];
extern s32 D_8004B360[];
s32 math_vector_length(V3 *);
void math_divide_vector(V3 *, V3 *, s32);
void gfx_load_lights_for_object(s32 *, s32 *);

void gfx_aim_light(Light *arg0, V3 *arg1, V3 *arg2, SV *arg3) {
    V3 d;

    switch (arg0->type) {
    case 1:
    case 2:
        d.x = -arg3->x;
        d.y = -arg3->y;
        d.z = -arg3->z;
        math_divide_vector(&d, &d, math_vector_length(&d));
        break;
    case 0:
    default:
        d.x = arg1->x - arg2->x;
        d.y = arg1->y - arg2->y;
        d.z = arg1->z - arg2->z;
        math_divide_vector(&d, &d, math_vector_length(&d));
        break;
    }
    switch (arg0->n) {
    case 0:
        D_8004B2F0[0] = d.x;
        D_8004B2F0[1] = d.y;
        D_8004B2F0[2] = d.z;
        break;
    case 1:
        D_8004B2F0[3] = d.x;
        D_8004B2F0[4] = d.y;
        D_8004B2F0[5] = d.z;
        break;
    case 2:
        D_8004B2F0[6] = d.x;
        D_8004B2F0[7] = d.y;
        D_8004B2F0[8] = d.z;
        break;
    }
    gfx_load_lights_for_object(D_8004B2F0, D_8004B360);
}
