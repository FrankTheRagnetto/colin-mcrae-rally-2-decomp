/* menu_get_last_rally_and_stage - Gives back the last rally and stage raced, so that the menus open with the cursor already on them. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x14]; u32 low : 23; u32 a : 4; u32 b : 4; u32 top : 1; } Game;
extern Game D_8004C64C;

void menu_get_last_rally_and_stage(s32 *arg0, s32 *arg1) {
    *arg0 = D_8004C64C.a;
    *arg1 = D_8004C64C.b;
}
