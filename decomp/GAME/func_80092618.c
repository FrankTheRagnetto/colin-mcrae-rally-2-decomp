/* gfx_draw_paint_chip - Draws one small flat chip flying off a car after a knock, in one of three colours taken from that car's own colour list and tinted by the scene light. (a best reading, not sure) */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 r, g, b, cd; } Col;
typedef struct { s32 unk0; Col c4; Col c8; Col cC; } Prim;
typedef struct { u8 pad0[0x10]; Vec pos; u8 pad1C[0xC]; void *unk28; s32 unk2C; u8 pad30[0x14]; s16 unk44; } Obj;
extern Prim D_800DB3D0;
extern Col *D_800DB400[];
extern Vec D_800DB418[][3];
void math_get_matrix_position(void *, void *);
void gfx_queue_world_triangle();
s32 gfx_set_triangle_depth_offset(s32);
void gfx_tint_particle_color(void *);

void gfx_draw_paint_chip(Obj *arg0) {
    struct { Vec pos; s32 p0; Vec d; s32 p1; Vec pts[3]; } sf;
    s32 row;
    s32 k;
    s32 i;
    s32 c;

    gfx_set_triangle_depth_offset(0x20);
    if (arg0->unk2C <= 0x12FFFF) {
        sf.pos = arg0->pos;
        math_get_matrix_position(&sf.d, arg0->unk28);
        sf.pos.x += sf.d.x;
        sf.pos.y += sf.d.y;
        sf.pos.z += sf.d.z;
        row = arg0->unk44 >> 8;
        k = arg0->unk44 - (row << 8);
        c = 0;
        if (k >= 3) {
            c = 1;
            if (k >= 6) {
                c = 2;
            }
        }
        for (i = 0; i < 3; i++) {
Vec *q = &(&sf.pos)[i]; Vec *p;
p = (Vec *)((u8 *)q + 0x20); 
p->x = D_800DB418[k][i].x + sf.pos.x;
p->y = D_800DB418[k][i].y + sf.pos.y;
p->z = D_800DB418[k][i].z + sf.pos.z;
        }
        D_800DB3D0.c4.r = D_800DB400[row][c].r;
        D_800DB3D0.c4.g = D_800DB400[row][c].g;
        D_800DB3D0.c4.b = D_800DB400[row][c].b;
        D_800DB3D0.c4.cd = 0xFF;
        gfx_tint_particle_color(&D_800DB3D0.c4);
        D_800DB3D0.cC = D_800DB3D0.c4;
        D_800DB3D0.c8 = D_800DB3D0.cC;
        gfx_queue_world_triangle(&sf.pts[0], &sf.pts[1], &sf.pts[2], &D_800DB3D0);
    }
}
