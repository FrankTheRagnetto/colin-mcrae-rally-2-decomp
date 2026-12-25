/* sys_list_get_nth - Finds the item at a given place in a chained list; used to pick light number so-and-so. */
typedef int s32;
typedef struct Node { struct Node *next; } Node;
typedef struct { Node *head; s32 count; } List;

Node *sys_list_get_nth(List *list, s32 n) {
    Node *p;

    if (n >= list->count) return 0;
    p = list->head;
    while (n > 0) {
        p = p->next;
        n--;
    }
    return p;
}
