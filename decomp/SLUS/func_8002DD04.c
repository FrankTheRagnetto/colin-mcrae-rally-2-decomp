/* gfx_free_scene_node - Removes an object from the 3D scene with everything attached to it, and frees its memory. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern M2C_UNK D_80049D60;
typedef struct Node { s32 unk0; struct Node *next; struct Node *child; struct Node *parent; s32 unk10; u8 pad[0xA0]; u8 type; u8 pad2[5]; u16 flags; } Node;

s32 gfx_free_scene_node(Node *arg0) {
    Node *p;
    Node *n;
    Node *par;

    p = arg0->child;
    while (p != NULL) {
        n = p->next;
        gfx_free_scene_node(p);
        p = n;
    }
    par = arg0->parent;
    if (par != NULL) {
        p = par->child;
        if (p == arg0) {
            par->child = arg0->next;
        } else {
            while (p->next != arg0) {
                p = p->next;
            }
            p->next = arg0->next;
        }
    }
    if (arg0->flags & 4) {
        if (arg0->unk10 != 0) {
            switch (arg0->type) {
            case 0:
                gfx_free_model(arg0->unk10);
                break;
            case 2:
                gfx_free_camera_record(arg0->unk10);
                break;
            case 1:
                gfx_free_light(arg0->unk10);
                break;
            }
        }
        sys_list_remove(&D_80049D60, arg0);
        sys_free_memory(arg0);
    } else {
        sys_list_remove(&D_80049D60, arg0);
    }
    return 1;
}
