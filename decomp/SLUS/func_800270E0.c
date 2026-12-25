/* sys_resize_memory - Changes the size of a piece of memory already reserved; used after loading to give back the part no longer needed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct Node { u32 size; struct Node *prev; struct Node *next; u8 data[1]; } Node;
extern Node *D_80049A84;
extern s32 D_80049A88;
Node *sys_alloc_memory(u32);
void sys_copy_memory(u8 *, u8 *, u32);
static inline Node *find(u8 *p) {
    Node *n;
    for (n = D_80049A84; n != NULL; n = n->next) {
        if (n->data == p) return n;
    }
    return NULL;
}
static inline s32 release(u8 *arg0) {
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
u8 *sys_resize_memory(u8 *arg0, u32 arg1) {
    Node *n = find(arg0);
    Node *q;
    arg1 = (arg1 + 3) & ~3;
    if (n == NULL) return NULL;
    if (n->size >= arg1) {
        D_80049A88 -= n->size - arg1;
        n->size = arg1;
        return arg0;
    }
    if ((u32)n + arg1 + 0xC < (u32)n->next) {
        D_80049A88 += arg1 - n->size;
        n->size = arg1;
        return arg0;
    }
    q = sys_alloc_memory(arg1);
    if (q == NULL) {
        release(arg0);
        return NULL;
    }
    sys_copy_memory(q->data, arg0, n->size);
    release(arg0);
    return q->data;
}
