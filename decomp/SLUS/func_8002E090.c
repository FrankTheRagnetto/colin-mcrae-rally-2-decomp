/* gfx_set_object_brightness - Sets how bright an object and the parts attached to it are drawn, used to darken a car in the shade. */
typedef unsigned char u8;
typedef struct Node { u8 pad0[4]; struct Node *next; struct Node *child; u8 padC[0xAB]; u8 flag; } Node;

void gfx_set_object_brightness(Node *arg0, u8 arg1) {
    Node *n;

    if (arg0 != 0) {
        arg0->flag = arg1;
        if (arg0->child != 0) {
            for (n = arg0->child; n != 0; n = n->next) {
                n->flag = arg1;
                if (n->child != 0) {
                    gfx_set_object_brightness(n->child, arg1);
                }
            }
        }
    }
}
