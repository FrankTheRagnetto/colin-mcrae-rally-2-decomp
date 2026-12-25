/* gfx_update_node_position - Works out where a part of the scene really stands from its own position and that of what it is attached to, and which track square it is in. Only if something moved. */
typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef int s32;
typedef struct { s32 r[9]; s32 t[3]; } Mtx;
typedef struct Node {
    u8 p0[0xC]; struct Node *parent; u8 p1[0x38];
    Mtx local; Mtx world; u8 p2[4];
    s16 sector; u8 p3[6]; u8 type; u8 p4[5]; u16 flags;
} Node;
void math_combine_transforms(Mtx *, Mtx *, Mtx *);
s16 trk_get_square_at_point(void *);

s32 gfx_update_node_position(Node *arg0) {
    Node *n;

    switch (arg0->type) {
    case 0:
    case 1:
    case 2:
    case 3:
        if ((arg0->flags & 1) || (arg0->parent->flags & 1)) {
            if (arg0->parent->type == 4) {
                arg0->world = arg0->local;
                arg0->sector = trk_get_square_at_point(arg0->local.t);
            } else if (arg0->flags & 2) {
                arg0->world = arg0->parent->world;
                arg0->sector = arg0->parent->sector;
            } else {
                math_combine_transforms(&arg0->world, &arg0->local, &arg0->parent->world);
                arg0->sector = trk_get_square_at_point(arg0->world.t);
            }
            for (n = arg0; n != 0; n = n->parent) {
                n->flags |= 1;
            }
        }
        break;
    }
    return 1;
}
