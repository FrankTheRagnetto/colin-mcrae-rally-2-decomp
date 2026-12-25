/* gfx_set_node_position - Sets where an object of the 3D scene stands, relative to what it is attached to. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
typedef struct { s32 x, y, z; } Vec;
typedef struct Node {
    u8 pad0[0xC];
    struct Node *next; /* C */
    u8 pad10[0x5C];
    Vec pos;           /* 6C */
    u8 pad78[0x42];
    u16 flags;         /* BA */
} Node;

void gfx_set_node_position(Node *arg0, Vec *arg1) {
    arg0->pos.x = arg1->x;
    arg0->pos.y = arg1->y;
    arg0->pos.z = arg1->z;
    arg0->flags &= ~2;
    while (arg0 != 0) {
        arg0->flags |= 1;
        arg0 = arg0->next;
    }
}
