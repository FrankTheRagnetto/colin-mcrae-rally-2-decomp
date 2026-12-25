/* gfx_mark_ghost_model - Puts a special mark on a model and all its parts; used only on the ghost car, so it is probably what makes it be drawn see-through. (a best reading, not sure) */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad0[0x24]; u8 flags; } Prim;
typedef struct Node {
    s32 unk0; struct Node *next; struct Node *child; s32 unkC;
    Prim *prim; u8 pad14[0xA0]; u8 hidden;
} Node;

void gfx_mark_ghost_model(Node *node) {
    if (node->hidden == 0) {
        Prim *prim = node->prim;
        if (prim != 0) {
            prim->flags |= 8;
        }
    }
    for (node = node->child; node != 0; node = node->next) {
        gfx_mark_ghost_model(node);
    }
}
