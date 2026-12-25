/* gfx_move_node_to_parent - Takes an object off what it is attached to and attaches it to something else, for example wheels taken off the car body. */
typedef int s32;
typedef struct Node { s32 x0; struct Node *next; struct Node *child; struct Node *parent; } Node;

s32 gfx_move_node_to_parent(Node *arg0, Node *arg1) {
    Node *p;

    if (arg0 == 0) return 0;
    p = arg0->parent;
    if (arg1 == p) return 0;
    if (p->child == arg0) {
        p->child = arg0->next;
    } else {
        p = p->child;
        while (p->next != arg0) {
            p = p->next;
            if (p == 0) return 0;
        }
        p->next = arg0->next;
    }
    arg0->parent = arg1;
    arg0->next = arg1->child;
    arg1->child = arg0;
    return 1;
}
