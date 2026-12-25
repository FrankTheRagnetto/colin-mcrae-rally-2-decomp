/* gfx_find_node_by_part - Finds a part of a model by its part number, such as a wheel or the steering wheel. */
#include "m2c_macros.h"
typedef unsigned char u8; typedef int s32;
typedef struct Node { s32 unk0; struct Node *next; struct Node *child; s32 unkC; s32 unk10; u8 id; } Node;

Node *gfx_find_node_by_part(Node *n, s32 id) {
    Node *r;

    while (n != 0) {
        if (n->id == id) {
            return n;
        }
        if (n->child != 0) {
            r = gfx_find_node_by_part(n->child, id);
            if (r != 0) {
                return r;
            }
        }
        n = n->next;
    }
    return 0;
}
