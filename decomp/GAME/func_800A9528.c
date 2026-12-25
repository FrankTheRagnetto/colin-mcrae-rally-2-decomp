/* gfx_move_particle_with_car - Adds the car's position to a particle, so that it stays with the car that made it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x2A4]; s32 dx; s32 dy; s32 dz; } Car;
typedef struct { u8 pad0[0x10]; s32 x; s32 y; s32 z; u8 pad1C[0x28]; s16 car; } Obj;
extern Car *D_800DE5D0[];

void gfx_move_particle_with_car(Obj *arg0) {
    s32 car = arg0->car;

    if (car <= 0) {
        arg0->x += D_800DE5D0[car]->dx;
        arg0->y += D_800DE5D0[car]->dy;
        arg0->z += D_800DE5D0[car]->dz;
    }
}
