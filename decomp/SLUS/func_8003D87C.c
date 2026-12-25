/* gfx_set_particle_kind_look - Gives one kind of particle its picture or list of animation pictures, and the special routines used when it is born, moves and is drawn. */
typedef int s32;
typedef struct { s32 p0[14]; s32 x38; s32 p3C[4]; s32 x4C; s32 p50[3]; s32 x5C, x60, x64, x68, x6C; } O;
extern s32 D_8004B33C;
extern O *D_8004B344;
extern O *D_8004B34C;
void gfx_set_particle_kind_look(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    if (arg0 < 0 || arg0 >= D_8004B33C) return;
    D_8004B34C = &D_8004B344[arg0];
    D_8004B34C->x38 = arg1;
    D_8004B34C->x4C = arg2;
    D_8004B34C->x64 = arg5;
    D_8004B34C->x68 = arg6;
    D_8004B34C->x6C = arg7;
    D_8004B34C->x60 = arg4;
    D_8004B34C->x5C = arg3;
}
