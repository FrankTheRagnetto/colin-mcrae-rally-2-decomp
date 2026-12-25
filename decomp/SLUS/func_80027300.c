/* sys_free_memory - Gives back a piece of memory reserved earlier; says 1 if it was found, 0 if not. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct Node { s32 size; struct Node *prev; struct Node *next; u8 data[1]; } Node;
extern Node *D_80049A84;
extern s32 D_80049A88;

static inline Node *find(u8 *p) {
    Node *n;
    for (n = D_80049A84; n != NULL; n = n->next) {
        if (n->data == p) return n;
    }
    return NULL;
}

s32 sys_free_memory(u8 *arg0) {
    Node *n;

    n = find(arg0);
    if (n == NULL) {
        return 0;
    }
    D_80049A88 -= n->size + 0xC;
    if (n->prev == NULL) {
        D_80049A84 = n->next;
    } else {
        n->prev->next = n->next;
    }
    if (n->next != NULL) {
        n->next->prev = n->prev;
    }
    return 1;
}

