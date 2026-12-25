/* gfx_set_part_list_visibility - Chooses on which players' screens a row of 3D parts, and everything attached to them, is shown. */
typedef unsigned char u8; typedef int s32;
typedef struct Node { s32 unk0; struct Node *next; struct Node *child; u8 pad[0xA8]; u8 unkB4; u8 unkB5; } Node;

void gfx_set_part_list_visibility(Node *arg0, u8 arg1) {
    Node *p;

    for (p = arg0; p != 0; p = p->next) {
        if (p->unkB4 == 0) {
            p->unkB5 = arg1;
            if (p->child != 0) {
                gfx_set_part_list_visibility(p->child, arg1);
            }
        }
    }
}
