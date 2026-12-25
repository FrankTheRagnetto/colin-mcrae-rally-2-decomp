/* race_set_championship_wins - Puts back a competitor's number of rally wins when a saved championship is loaded. */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad[0x70]; s8 unk70; } Obj;
extern u8 D_80050640[];

void race_set_championship_wins(s32 arg0, s8 arg1) {
    ((Obj *)(arg0 + D_80050640))->unk70 = arg1;
}
