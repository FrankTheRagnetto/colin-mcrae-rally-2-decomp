/* func_8003E784 -  (a best reading, not sure) */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { u8 pad0[0x20]; s32 unk20; } Obj;
void _padSetCmd(Obj *, s8, s32, s8);

void func_8003E784(Obj *arg0) {
    _padSetCmd(arg0, 0x4D, arg0->unk20, 6);
}
