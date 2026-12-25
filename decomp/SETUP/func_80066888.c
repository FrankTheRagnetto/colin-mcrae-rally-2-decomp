/* math_turn_point_with_car - Finds where a point fixed to a car would be if the car were turned to a given angle, and leaves the car as it was. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { s32 m[3][3]; Vec t; } Frame;
typedef struct { u8 pad0[0x48]; Frame f; } Obj;
typedef struct { s32 x0, x4; Obj *obj; u8 padC[0x10]; } Ent;
extern Ent D_80078F30[];
void math_rotate_vector(Vec *, Vec *, Frame *);
void gfx_set_node_rotation(Obj *, s32);

void math_turn_point_with_car(s32 arg0, Vec *arg1, Vec *arg2, s32 arg3) {
    Frame save;

    save = D_80078F30[arg0].obj->f;
    gfx_set_node_rotation(D_80078F30[arg0].obj, arg3);
    math_rotate_vector(arg2, arg1, &D_80078F30[arg0].obj->f);
    D_80078F30[arg0].obj->f = save;
}
