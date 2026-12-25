/* race_get_finish_place - Tells in which place a car finished, counting from 0 for the winner. */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad[0x300]; s8 unk300; } Obj;
extern u8 race_order_data[]; /* data, named func_ by the splitter */

s8 race_get_finish_place(s32 arg0) {
    return ((Obj *)(arg0 + race_order_data))->unk300;
}
