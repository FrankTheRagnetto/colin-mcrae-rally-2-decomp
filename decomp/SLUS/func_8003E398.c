/* sys_list_remove - Takes one item out of a chained list, wherever it sits, and lowers the count; does nothing if the item is not there. */
typedef unsigned char u8; typedef int s32;
typedef struct Node { struct Node *next; } Node;
typedef struct { Node *head; s32 count; } List;
extern Node *D_8004B39C;

static __inline__ u8 find(List *list, Node *node) {
    Node *p;
    if (list == 0) return 0;
    p = list->head;
    D_8004B39C = 0;
    while (p != 0) {
        if (p == node) return 1;
        D_8004B39C = p;
        p = p->next;
    }
    return 0;
}

s32 sys_list_remove(List *list, Node *node) {
    if (find(list, node)) {
        if (D_8004B39C == 0) {
            list->head = node->next;
        } else {
            D_8004B39C->next = node->next;
        }
        node->next = 0;
        list->count--;
        return 1;
    }
    return 0;
}
