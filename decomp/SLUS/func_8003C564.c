/* gfx_set_light_color - Changes the colour and strength of a light already in the 3D scene, at once. */
typedef short s16; typedef int s32; typedef unsigned char u8;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { u8 pad0[0x1C]; s32 id; } Light;
typedef struct { u8 pad0[0x10]; Light *light; } Obj;
extern MATRIX D_8004B2D0;
void SetColorMatrix(MATRIX *);

void gfx_set_light_color(Obj *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Light *l = arg0->light;

    D_8004B2D0.m[0][l->id] = arg1 >> 4;
    D_8004B2D0.m[1][l->id] = arg2 >> 4;
    D_8004B2D0.m[2][l->id] = arg3 >> 4;
    SetColorMatrix(&D_8004B2D0);
}
