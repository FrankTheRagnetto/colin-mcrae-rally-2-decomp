/* menu_add_back_line - Adds a line that takes the player back to the previous page, like No or Done, with an optional action first. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 unk0; union { s32 w; struct { s16 h; u8 b; u8 type; } s; } u; s16 unk8; u8 unkA; u8 unkB; s32 unkC; s32 unk10; } I;
typedef struct { u8 pad[6]; s8 n; u8 pad2[9]; I item[1]; } A;

void menu_add_back_line(A *arg0, s32 arg1, s16 arg2, s32 arg3, s32 arg4) {
    I *p = &arg0->item[arg0->n];
    s32 v;

    p->unk0 = 0;
    p->u.s.h = -1;
    p->u.s.type = 0;
    p->unk8 = 0;
    p->unk10 = 0;
    p->unkA = 0;
    p->unkB = 0;
    p->unkC = 0;
    p->u.w |= 0x10000;
    p->u.w |= 0x20000;
    p->u.w &= ~0x40000;
    p->u.w &= ~0x80000;
    arg0->item[arg0->n].unk0 = arg1;
    arg0->item[arg0->n].u.s.h = arg2;
    arg0->item[arg0->n].u.s.type = 1;
    arg0->item[arg0->n].unk8 = arg4;
    arg0->item[arg0->n].unk10 = arg3;
    arg0->n++;
}
