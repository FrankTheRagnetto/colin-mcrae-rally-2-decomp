/* gfx_attach_loaded_node - Attaches a just-loaded model part under another object of the scene, last in line; with nothing to attach to, places it at the origin. */
typedef unsigned char u8; typedef int s32;
typedef struct Node {
    s32 unk0;
    struct Node *next;   /* 4 */
    struct Node *child;  /* 8 */
    struct Node *parent; /* C */
    u8 pad[0x38];
    u8 unk48[0x30];
    u8 unk78[1];
} Node;
void math_set_identity_transform(void *);

void gfx_attach_loaded_node(Node *arg0, Node *arg1) {
    Node *p;

    if (arg1 != 0) {
        if (arg1->child != 0) {
            p = arg1->child;
            while (p->next != 0) {
                p = p->next;
            }
            p->next = arg0;
        } else {
            arg1->child = arg0;
        }
        arg0->parent = arg1;
        return;
    }
    math_set_identity_transform(arg0->unk78);
    math_set_identity_transform(arg0->unk48);
}
