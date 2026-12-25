/* gfx_place_node_from_base - Puts an object of the 3D scene back to its base position, then turns and shifts it by the given amounts. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
typedef struct { s32 v[12]; } Mat;
typedef struct Node { s32 x0, x4, x8; struct Node *next; s32 x10, x14; Mat a; Mat b; u8 p[0xB4 - 0x78]; u8 type; u8 q[5]; u16 flags; } Node;
void gfx_turn_and_shift_node(Node *, s32, s32);

void gfx_place_node_from_base(Node *n, s32 arg1, s32 arg2) {
    Node *p;

    switch (n->type) {
    case 0:
    case 3:
        n->b = n->a;
        gfx_turn_and_shift_node(n, arg1, arg2);
        break;
    case 1:
    case 2:
        n->b = n->a;
        gfx_turn_and_shift_node(n, arg1, arg2);
        break;
    }
    n->flags &= ~2;
    for (p = n; p != 0; p = p->next) {
        p->flags |= 1;
    }
}
