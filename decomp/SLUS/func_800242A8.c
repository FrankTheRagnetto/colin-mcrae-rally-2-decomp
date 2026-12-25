/* race_get_rally_place - Tells which place a competitor holds in the overall rally table, counting from 0. */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad[0x10]; s8 unk10; } Obj;
extern u8 D_800506C0[];

s8 race_get_rally_place(s32 arg0) {
    return ((Obj *)(arg0 + D_800506C0))->unk10;
}
