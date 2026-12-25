/* gfx_set_node_rotation - Sets which way an object of the 3D scene is turned, measured from its base direction, without moving it. Used for the steering wheel, wipers and the driver's head. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct O { u8 p0[0xC]; struct O *next; u8 p1[8]; s32 a[3][3]; u8 p2[0xC]; s32 b[3][3]; u8 p3[0xB4 - 0x6C]; u8 kind; u8 p4[5]; u16 flags; } O;
void sys_fill_memory(void *, s32, s32);
void gfx_turn_and_shift_node(O *, s32 *, s32);
#define BODY arg0->b[0][0] = arg0->a[0][0]; arg0->b[1][0] = arg0->a[1][0]; arg0->b[2][0] = arg0->a[2][0]; \
 arg0->b[0][1] = arg0->a[0][1]; arg0->b[1][1] = arg0->a[1][1]; arg0->b[2][1] = arg0->a[2][1]; \
 arg0->b[0][2] = arg0->a[0][2]; arg0->b[1][2] = arg0->a[1][2]; arg0->b[2][2] = arg0->a[2][2]; \
 gfx_turn_and_shift_node(arg0, sp10, arg1);

void gfx_set_node_rotation(O *arg0, s32 arg1) {
    s32 sp10[3];
    O *o;
    s32 f;

    sys_fill_memory(sp10, 0, 0xC);
    switch (arg0->kind) {
    case 0:
        BODY
        break;
    case 1:
    case 2:
        BODY
        break;
    case 3:
        BODY
        break;
    }
    f = arg0->flags;
    o = arg0;
    o->flags = f & 0xFFFD;
    while (o != NULL) {
        o->flags |= 1;
        o = o->next;
    }
}
