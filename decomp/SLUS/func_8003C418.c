/* gfx_free_light - Removes a light from the 3D scene: turns its colour to black, takes it off the list of lights and gives its memory back. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { u8 pad0[0x1C]; s32 unk1C; } Obj;
extern MATRIX D_8004B2D0;
extern u8 D_8004B2C8[];
void SetColorMatrix(MATRIX *);
void sys_list_remove(void *, Obj *);
void sys_free_memory(Obj *);

void gfx_free_light(Obj *arg0) {
    D_8004B2D0.m[0][arg0->unk1C] = 0;
    D_8004B2D0.m[1][arg0->unk1C] = 0;
    D_8004B2D0.m[2][arg0->unk1C] = 0;
    SetColorMatrix(&D_8004B2D0);
    sys_list_remove(D_8004B2C8, arg0);
    sys_free_memory(arg0);
}
