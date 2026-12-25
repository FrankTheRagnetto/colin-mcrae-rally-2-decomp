/* menu_add_value_line - Adds a line whose value the player changes with left and right, such as a volume or an on/off option. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 unk0; union { s32 w; struct { s16 h; u8 b; u8 type; } s; struct { u32 h : 16; u32 f0 : 1; u32 f1 : 1; u32 f2 : 1; u32 f3 : 1; u32 r : 12; } f; } u; s16 unk8; u8 unkA; u8 unkB; s32 unkC; s32 unk10; } I;
typedef struct { u8 pad[6]; s8 n; u8 pad2[9]; I item[1]; } A;

void menu_add_value_line(A *arg0, s32 arg1, s16 arg2, s32 arg3, s32 arg4, u8 arg5, s32 arg6, s32 arg7, s32 arg8) {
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
    arg0->item[arg0->n].u.s.type = 3;
    arg0->item[arg0->n].unkA = arg3;
    arg0->item[arg0->n].unkB = arg4;
    arg0->item[arg0->n].u.f.f2 = arg5;
    arg0->item[arg0->n].unk8 = arg8;
    arg0->item[arg0->n].unk10 = arg7;
    arg0->n++;
}
