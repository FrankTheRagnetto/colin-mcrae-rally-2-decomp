/* gfx_create_scene_node - Creates a new empty object of the 3D scene and attaches it under another one, last in line. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct Node {
    s32 unk0; struct Node *next; struct Node *child; struct Node *parent; s32 unk10; s32 unk14;
    s32 m18[12]; s32 m48[12]; s32 m78[12];
    s32 unkA8; s16 unkAC; u8 padAE[6]; u8 unkB4; u8 unkB5; u8 unkB6; u8 unkB7; u8 unkB8; u8 unkB9; u16 unkBA;
} Node;
extern u8 D_80049D5C;
extern s32 D_80049D60[];
void gfx_free_all_scene_nodes(void);
void sys_register_cleanup(void (*)(void), s32);
Node *sys_alloc_memory(s32);
void sys_list_add_first(void *, Node *);
void math_set_identity_transform(void *);

Node *gfx_create_scene_node(Node *arg0) {
    Node *n;
    Node *p;

    if (D_80049D5C == 0) {
        sys_register_cleanup(gfx_free_all_scene_nodes, 0);
        D_80049D5C = 1;
    }
    n = sys_alloc_memory(0xBC);
    if (n == NULL) {
        return NULL;
    }
    sys_list_add_first(D_80049D60, n);
    n->unkB4 = 3;
    n->unkB5 = 0xFF;
    n->unkB8 = 0xFF;
    n->unkB7 = 0xFF;
    n->next = NULL;
    n->child = NULL;
    n->unk10 = 0;
    n->parent = NULL;
    n->unkB6 = 0;
    n->unkAC = -1;
    n->unkA8 = 0;
    n->unkBA = (n->unkBA & 0xFFED) | 5;
    math_set_identity_transform(n->m18);
    math_set_identity_transform(n->m48);
    math_set_identity_transform(n->m78);
    if (arg0 != NULL) {
        if (arg0->child != NULL) {
            for (p = arg0->child; p->next != NULL; p = p->next) {
            }
            p->next = n;
        } else {
            arg0->child = n;
        }
        n->parent = arg0;
    } else {
        math_set_identity_transform(n->m78);
        math_set_identity_transform(n->m48);
    }
    return n;
}
