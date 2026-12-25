/* menu_set_allowed_controls - Switches on or off, one by one, what the player may do on a page: move the cursor, change values, confirm, go back. */
typedef unsigned char u8; typedef unsigned int u32; typedef int s32;
typedef struct { s32 unk0[3]; u32 low : 16; u32 b16 : 1; u32 b17 : 1; u32 b18 : 1; u32 b19 : 1; u32 high : 12; } Obj;
void menu_set_allowed_controls(Obj *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4) {
    arg0->b16 = arg1;
    arg0->b17 = arg2;
    arg0->b18 = arg3;
    arg0->b19 = arg4;
}
