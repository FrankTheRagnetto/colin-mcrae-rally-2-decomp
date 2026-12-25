/* ai_setup_ghost_car - Marks a car as the ghost car and hides one special kind of piece in its two models. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct Node { s32 a; struct Node *next; struct Node *child; u8 pC[8]; u8 kind; u8 p15[0xA0]; s8 on; } Node;
typedef struct { u8 p0[0x6D8]; Node *n0; Node *n1; u8 p6E0[0x43C]; s8 flag; } Car;
typedef struct { s32 a; Car *car; s8 b8, b9; } G;
extern G D_800DE3A0;
void ai_hide_ghost_model_parts(Node *);

void ai_setup_ghost_car(Car *arg0) {
    Node *n;

    D_800DE3A0.car = arg0;
    arg0->flag = 1;
    D_800DE3A0.b9 = -1;
    if (arg0->n0->kind == 6) arg0->n0->on = 0;
    if (arg0->n1->kind == 6) arg0->n1->on = 0;
    n = arg0->n0->child;
    while (n != NULL) {
        if (n->kind == 6) n->on = 0;
        if (n->child != NULL) ai_hide_ghost_model_parts(n->child);
        n = n->next;
    }
    n = arg0->n1->child;
    while (n != NULL) {
        if (n->kind == 6) n->on = 0;
        if (n->child != NULL) ai_hide_ghost_model_parts(n->child);
        n = n->next;
    }
}
