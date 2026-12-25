/* gfx_set_part_blend_mode - Chooses how the see-through surfaces of one model piece, such as car glass, mix with what is behind them. */
typedef int s32; typedef unsigned char u8; typedef unsigned short u16;
typedef struct { u8 pad[6]; u8 v; u8 pad7[5]; } Prim;
typedef struct { u16 unk0; u16 n; Prim *prims; } Mesh;
typedef struct { u16 flags; u16 unk2; } Tex;
typedef struct { s32 unk0; Tex *tex; u8 pad[0x10]; Mesh mesh; } Model;
typedef struct { u8 pad[0x10]; Model *model; u8 pad14[0xA0]; u8 kind; } Obj;

void gfx_set_part_blend_mode(Obj *arg0, s32 arg1) {
    Model *m;
    Mesh *mesh;
    Prim *p;
    s32 i;

    if (arg0->kind == 0) {
        m = arg0->model;
        mesh = &m->mesh;
        if (m != 0) {
            for (i = 0, p = mesh->prims; i < mesh->n; i++, p++) {
                m->tex[p->v].flags = (m->tex[p->v].flags & 0xFF9F) | (arg1 << 5);
            }
        }
    }
}
