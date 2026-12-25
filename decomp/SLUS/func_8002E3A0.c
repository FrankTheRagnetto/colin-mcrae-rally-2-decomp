/* gfx_set_object_visibility - Chooses on which players' screens an object and all the parts attached to it are shown. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct Node { u8 pad0[4]; struct Node *next; struct Node *child; u8 padC[0xA8]; u8 unkB4; u8 unkB5; } Node;
void gfx_set_part_list_visibility(Node *, u8);

void gfx_set_object_visibility(Node *arg0, u8 arg1) {
    Node *p;

    if (arg0 != NULL) {
        arg0->unkB5 = arg1;
        if (arg0->child != NULL) {
            for (p = arg0->child; p != NULL; p = p->next) {
                if (p->unkB4 == 0) {
                    p->unkB5 = arg1;
                    if (p->child != NULL) {
                        gfx_set_part_list_visibility(p->child, arg1);
                    }
                }
            }
        }
    }
}
