/* race_get_arcade_grid_place - Tells which place in the table a driver had before this arcade race, used to line up the cars. */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad[0x50]; s8 unk50; } Obj;
extern u8 D_80050720[];

s8 race_get_arcade_grid_place(s32 arg0) {
    return ((Obj *)(arg0 + D_80050720))->unk50;
}
